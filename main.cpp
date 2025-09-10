#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "gpu_memory_simulator.h"

// --- Simulation Scenarios ---

void run_buddy_allocator_demo() {
    std::cout << "\n=========================================\n";
    std::cout << "    Running Buddy Allocator Demo       \n";
    std::cout << "=========================================\n";

    // Initialize simulator with Buddy Allocator (1MB of memory)
    GpuMemorySimulator simulator(AllocationStrategy::BUDDY, 1024 * 1024);

    // Scenario: Allocate a few resources of different sizes
    unsigned int tex1 = simulator.create_texture("MainScene_Albedo", 200000); // ~200KB
    unsigned int buf1 = simulator.create_buffer("VertexData_PlayerModel", 150000); // ~150KB
    unsigned int tex2 = simulator.create_texture("UI_Icons", 60000); // ~60KB
    unsigned int buf2 = simulator.create_buffer("ShaderConstants", 100); // 100 bytes

    simulator.print_memory_layout();
    simulator.print_resource_list();

    // Scenario: Release some resources to create holes in memory
    simulator.release_resource(buf1);
    simulator.release_resource(tex2);

    std::cout << "\n--- After releasing resources ---\n";
    simulator.print_memory_layout();

    // Scenario: Allocate new resources that may fill the holes
    unsigned int tex3 = simulator.create_texture("Skybox_Texture", 128000); // Should fit in buf1's old spot
    
    // This allocation might fail if fragmentation is high
    unsigned int big_buf = simulator.create_buffer("LargeComputeBuffer", 500000); 

    simulator.print_memory_layout();
    simulator.print_resource_list();
    
    // Display performance report
    simulator.get_profiler().print_report();
}

void run_slab_allocator_demo() {
    std::cout << "\n=========================================\n";
    std::cout << "     Running Slab Allocator Demo       \n";
    std::cout << "=========================================\n";

    // Initialize simulator with Slab Allocator (1024 bytes total, 64-byte slabs)
    // Ideal for many small, fixed-size allocations.
    GpuMemorySimulator simulator(AllocationStrategy::SLAB, 1024, 64);

    // Scenario: Allocate many small, uniform-sized objects (e.g., particles, UI elements)
    std::vector<unsigned int> particle_buffers;
    for (int i = 0; i < 15; ++i) {
        unsigned int id = simulator.create_buffer("Particle_" + std::to_string(i), 50); // Each fits in a 64-byte slab
        if (id != 0) {
            particle_buffers.push_back(id);
        }
    }
    
    simulator.print_memory_layout();

    // Scenario: Release every other particle to fragment the slabs
    for (size_t i = 0; i < particle_buffers.size(); i += 2) {
        simulator.release_resource(particle_buffers[i]);
    }

    std::cout << "\n--- After releasing some particles ---\n";
    simulator.print_memory_layout();

    // Scenario: Allocate more particles, they should fill the created holes efficiently
    std::cout << "\n--- Allocating new particles ---\n";
    for (int i = 0; i < 5; ++i) {
        simulator.create_buffer("New_Particle_" + std::to_string(i), 60);
    }
    
    simulator.print_memory_layout();
    simulator.print_resource_list();

    // Display performance report
    simulator.get_profiler().print_report();
}

void run_stress_test(AllocationStrategy strategy, size_t mem_size, int iterations) {
    std::cout << "\n=========================================\n";
    std::cout << "      Running Stress Test (" << (strategy == AllocationStrategy::BUDDY ? "Buddy" : "Slab") << ")     \n";
    std::cout << "=========================================\n";
    
    // For Slab, we need a reasonable slab size for the random allocations
    size_t slab_size = (strategy == AllocationStrategy::SLAB) ? 2048 : 0;
    GpuMemorySimulator simulator(strategy, mem_size, slab_size);
    std::vector<unsigned int> allocated_ids;
    
    srand(static_cast<unsigned int>(time(0)));

    for (int i = 0; i < iterations; ++i) {
        // Decide whether to allocate or deallocate
        if (allocated_ids.empty() || (rand() % 100) < 70) { // 70% chance to allocate
            size_t alloc_size = 1 + (rand() % (slab_size > 0 ? slab_size - 1 : 10000));
            unsigned int id = simulator.create_buffer("Stress_Obj_" + std::to_string(i), alloc_size);
            if (id != 0) {
                allocated_ids.push_back(id);
            }
        } else { // 30% chance to deallocate
            size_t index_to_remove = rand() % allocated_ids.size();
            simulator.release_resource(allocated_ids[index_to_remove]);
            allocated_ids.erase(allocated_ids.begin() + index_to_remove);
        }

        if (i > 0 && i % (iterations / 10) == 0) {
            std::cout << "Iteration " << i << "/" << iterations << " complete. Allocated objects: " << allocated_ids.size() << std::endl;
        }
    }

    std::cout << "\n--- Stress Test Final State ---\n";
    simulator.print_memory_layout();
    simulator.get_profiler().print_report();
}

int main() {
    run_buddy_allocator_demo();
    run_slab_allocator_demo();
    
    // A more intense stress test
    run_stress_test(AllocationStrategy::BUDDY, 4 * 1024 * 1024, 5000); // 4MB memory, 5000 operations

    return 0;
}

