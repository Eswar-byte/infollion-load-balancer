#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <random>
#include "httplib.h"

using namespace std;

// list of our active servers
vector<string> servers = {"Node-A", "Node-B", "Node-C"};

// map to remember which IP goes to which server (sticky sessions)
unordered_map<string, string> active_sessions;

// quick helper to spit out a random IPv4 string for testing
string get_random_ip() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, 255);
    
    return to_string(dist(gen)) + "." + 
           to_string(dist(gen)) + "." + 
           to_string(dist(gen)) + "." + 
           to_string(dist(gen));
}

void log_request(const string& client_ip, const string& target_server) {
    cout << " -> IP: " << client_ip << " routed to " << target_server << endl;
}

// main load balancer routing logic
string route_request(const string& client_ip) {
    // if we've seen this ip before, send them to their assigned server
    if (active_sessions.count(client_ip)) {
        string assigned = active_sessions[client_ip];
        log_request(client_ip, assigned);
        return assigned;
    }

    // new ip: calculate a hash so we can pick a server deterministically
    hash<string> hasher;
    size_t ip_hash = hasher(client_ip);
    
    // assign server using modulo against the current server count
    string assigned = servers[ip_hash % servers.size()];

    // save it in the cache for next time
    active_sessions[client_ip] = assigned;

    log_request(client_ip, assigned);
    return assigned;
}

// test runner
void run_test_simulation(int num_requests = 5) {
    cout << "--- normal random traffic ---" << endl;
    for (int i = 0; i < num_requests; i++) {
        route_request(get_random_ip());
    }

    cout << "\n--- testing sticky sessions ---" << endl;
    string test_ip = "192.168.1.100";
    route_request(test_ip); // first hit
    route_request(test_ip); // should hit the exact same server

    cout << "\n--- simulating scaling up ---" << endl;
    servers.push_back("Node-D"); 
    route_request(test_ip); // must STILL be the original server from the cache
}

int main() {
    httplib::Server svr;

    cout << "Starting Load Balancer API on port 8080..." << endl;

    // Define the API endpoint
    svr.Get("/route", [](const httplib::Request& req, httplib::Response& res) {
        // Grab the IP from the request header, or generate a random one if testing locally
        string client_ip = req.has_header("X-Forwarded-For") 
                           ? req.get_header_value("X-Forwarded-For") 
                           : get_random_ip();
        
        string assigned_server = route_request(client_ip);
        
        // Return a simple JSON-like response
        string response_json = "{\"client_ip\": \"" + client_ip + "\", \"routed_to\": \"" + assigned_server + "\"}";
        res.set_content(response_json, "application/json");
    });

    // Run the server on localhost
    svr.listen("0.0.0.0", 8080);
    
    return 0;
}