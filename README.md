# GPU Memory Management Simulator

**Tech:** C++17 · CMake · Buddy Allocator · Slab Allocator · Profiler · Cross-platform

A C++ simulator that models low-level GPU memory management for graphics resources (textures, buffers).  
This repository demonstrates allocator design, fragmentation analysis, and allocation-performance profiling. It is designed to highlight system-programming and GPU memory concepts relevant to system-software roles.

---

## Table of Contents
- [Project Goal](#project-goal)  
- [Key Features](#key-features)  
- [Prerequisites](#prerequisites)  
- [Build & Run](#build--run)  
  - [Linux / macOS](#linux--macos)  
  - [Windows (PowerShell / Visual Studio)](#windows-powershell--visual-studio)  
- [Usage & CLI Options](#usage--cli-options)  
- [Example Output](#example-output)  
- [How It Works (High Level)](#how-it-works-high-level)  
- [Code Structure](#code-structure)  
- [Performance & Profiling](#performance--profiling)  
- [Stress Testing](#stress-testing)  
- [Troubleshooting & Notes](#troubleshooting--notes)  
- [Contributing](#contributing)  
- [License](#license)  
- [Author / Contact](#author--contact)

---

## Project Goal
Simulate and compare Buddy and Slab allocation strategies for GPU-like resources, measure fragmentation and allocation latency, and stress-test allocator robustness under realistic workloads. Useful for learning allocator trade-offs and for demonstrating system-level programming skills.

---

## Key Features
- Two allocation strategies:
  - **Buddy allocator** (variable-size blocks, split/merge semantics).  
  - **Slab allocator** (fast allocations for fixed-size objects).
- Simulates GPU resources (textures, buffers) with resource handles.
- Built-in **Profiler**: measures allocation latency, success/failure counts, memory utilization, and fragmentation.
- Fragmentation analysis for Buddy allocator (external fragmentation %).
- Stress-test scenarios: randomized allocate/free sequences to simulate heavy workloads.
- Cross-platform build via CMake (Linux, macOS, Windows).

---

## Prerequisites
- C++17-compatible compiler (GCC 9+, Clang 10+, or MSVC 2019+).  
- CMake ≥ 3.10.  
- (Optional) Tools: `valgrind`, `perf`, or platform profilers for deeper analysis.

---

## Build & Run

> Replace `<your-repo>` and `<your-username>` with your actual repo details if cloning.

### Linux / macOS
```bash
# clone (if not already)
git clone https://github.com/<your-username>/<your-repo>.git
cd <your-repo>

# out-of-source build (recommended)
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release

# run default simulation
./GPUMemorySimulator
