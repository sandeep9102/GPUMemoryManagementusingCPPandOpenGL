GPU Memory Management Simulator🎯 Project GoalThis project is a C++ simulation of a low-level GPU memory manager, designed to tackle the core challenges of memory allocation, fragmentation, and performance tracking within a graphics pipeline. It was developed specifically to address the requirements of the NVIDIA System Software Engineering Intern role, demonstrating practical application of operating system fundamentals, C++ programming, and computer architecture concepts in a domain relevant to NVIDIA's Chip Resource Manager.✨ Key FeaturesDual Allocation Strategies: Implements and contrasts two classic memory management algorithms:Buddy Allocator: Ideal for managing memory blocks of varying sizes, minimizing external fragmentation through block splitting and merging.Slab Allocator: Optimized for frequent, fast allocation/deallocation of small, fixed-size objects, eliminating external fragmentation entirely.Realistic GPU Simulation: Simulates the allocation and deallocation of common GPU resources like textures and buffers through a simplified graphics API wrapper.Performance Profiling: A built-in profiler tracks key metrics, including:Average allocation time.Memory usage percentage.Number of successful vs. failed allocations.Fragmentation Analysis: Calculates and reports the external fragmentation percentage for the Buddy Allocator, providing insight into memory efficiency.Cross-Platform Build: Uses CMake to ensure the project can be easily compiled and run on both Windows and Linux environments.Stress Testing: Includes a scenario to test the allocators under high load with randomized allocation and deallocation patterns.🔧 How It WorksThe simulator is built around a core IMemoryAllocator interface, which allows the GpuMemorySimulator to seamlessly switch between different allocation strategies (Buddy or Slab).The main function sets up various demo scenarios.The GpuMemorySimulator receives requests to create resources (e.g., create_texture).It forwards the size request to the active memory allocator (BuddyAllocator or SlabAllocator).The allocator finds a suitable memory block, records the allocation, and returns the address.The simulator creates a GpuResource handle to track this allocation.Throughout the process, the Profiler records timings and statistics, which are printed at the end of each scenario.🚀 Getting StartedPrerequisitesA C++17 compatible compiler (GCC, Clang, or MSVC)CMake (version 3.10 or higher)Build and Run InstructionsClone the Repository:git clone <your-repository-url>
cd <repository-folder>
Create a Build Directory: It's best practice to build outside the source directory.mkdir build
cd build
Configure with CMake:cmake ..
Compile the Project:cmake --build .
Run the Executable: The final executable will be located inside the build directory.On Windows:.\Debug\GPUMemorySimulator.exe
On Linux/macOS:./GPUMemorySimulator
📂 Code Structure.
├── CMakeLists.txt              # Build script for CMake
├── README.md                   # This file
├── main.cpp                    # Main application driver with simulation scenarios
├── memory_allocator.h          # Header for memory allocation strategies (Buddy, Slab)
├── memory_allocator.cpp        # Implementation of Buddy and Slab allocators
├── gpu_memory_simulator.h      # Header for the main GPU simulation class
├── gpu_memory_simulator.cpp    # Implementation of the GPU simulator
├── profiler.h                  # Header for the performance profiler
└── profiler.cpp                # Implementation of the profiler
