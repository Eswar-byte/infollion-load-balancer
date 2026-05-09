# ⚖️ Infollion Task: Sticky-Session Load Balancer

![Language](https://img.shields.io/badge/Language-C++11-blue.svg)
![Type](https://img.shields.io/badge/Type-Backend_API-success.svg)

## 📖 Overview
This repository contains the backend implementation for the Infollion Software Developer Intern task. It is a lightweight, in-memory HTTP load balancer built entirely in C++. 

Instead of a basic random-routing strategy, this load balancer implements **Sticky Sessions** using a deterministic **IP Hashing algorithm**. This guarantees that requests from a specific client IP address are consistently routed to the exact same server node, even as the pool of available nodes changes.

### Core Features
* **Deterministic Routing:** Utilizes `std::hash` to map incoming IP addresses to specific server nodes.
* **Sticky Sessions:** Implements an in-memory caching layer (`std::unordered_map`) to provide **O(1)** lookup times for returning IPs.
* **Zero-Dependency Architecture:** Uses standard template libraries and a single-header HTTP framework (`cpp-httplib`) for maximum portability and effortless compilation.
* **Real-time Logging:** Console output tracks incoming requests and their assigned routing destinations.

---

## ⚙️ Prerequisites
To build and run this project, you will need:
1. A C++ compiler supporting the C++11 standard or later (e.g., `g++`, `clang++`).
2. The `cpp-httplib` single-header library. 
   *(Note: `httplib.h` is strictly a header file and requires no complex CMake configurations or package managers).*

---

## 🚀 Setup & Build Instructions

**1. Clone the repository and navigate to the project directory:**
```bash
git clone <your-github-repo-url-here>
cd <your-folder-name>