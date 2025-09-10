#include "gpu_memory_simulator.h"
#include <iostream>
#include <stdexcept>

GpuMemorySimulator::GpuMemorySimulator(AllocationStrategy strategy, size_t total_memory, size_t slab_size)
    : profiler(total_memory) {
    allocator = create_allocator(strategy, total_memory, slab_size);
    if (!allocator) {
        throw std::runtime_error("Failed to create memory allocator.");
    }
}

unsigned int GpuMemorySimulator::create_texture(const std::string& name, size_t size) {
    profiler.start_allocation_timer();
    auto address_opt = allocator->allocate(size);
    profiler.stop_allocation_timer();

    if (address_opt) {
        unsigned int id = next_resource_id++;
        size_t address = *address_opt;
        resources[id] = {id, name, GpuResourceType::TEXTURE, size, address};
        profiler.record_allocation(size);
        std::cout << "Allocated Texture '" << name << "' (ID: " << id << ") of size " << size << " at address " << address << std::endl;
        return id;
    } else {
        std::cerr << "Failed to allocate Texture '" << name << "' of size " << size << ". Not enough memory." << std::endl;
        profiler.record_failed_allocation();
        return 0; // 0 represents an invalid ID
    }
}

unsigned int GpuMemorySimulator::create_buffer(const std::string& name, size_t size) {
    profiler.start_allocation_timer();
    auto address_opt = allocator->allocate(size);
    profiler.stop_allocation_timer();

    if (address_opt) {
        unsigned int id = next_resource_id++;
        size_t address = *address_opt;
        resources[id] = {id, name, GpuResourceType::BUFFER, size, address};
        profiler.record_allocation(size);
        std::cout << "Allocated Buffer '" << name << "' (ID: " << id << ") of size " << size << " at address " << address << std::endl;
        return id;
    } else {
        std::cerr << "Failed to allocate Buffer '" << name << "' of size " << size << ". Not enough memory." << std::endl;
        profiler.record_failed_allocation();
        return 0; // 0 represents an invalid ID
    }
}

void GpuMemorySimulator::release_resource(unsigned int resource_id) {
    auto it = resources.find(resource_id);
    if (it != resources.end()) {
        const auto& resource = it->second;
        std::cout << "Releasing resource '" << resource.name << "' (ID: " << resource_id << ") from address " << resource.address << std::endl;
        allocator->deallocate(resource.address);
        profiler.record_deallocation(resource.size);
        resources.erase(it);
    } else {
        std::cerr << "Warning: Attempted to release non-existent resource with ID " << resource_id << std::endl;
    }
}

void GpuMemorySimulator::run_defragmentation() {
    std::cout << "\n--- Running Defragmentation ---\n";
    profiler.start_defrag_timer();
    auto address_map = allocator->defragment();
    profiler.stop_defrag_timer();
    
    if (!address_map.empty()) {
        std::cout << "Memory remapped. Updating resource addresses...\n";
        for (auto& pair : resources) {
            auto& resource = pair.second;
            auto it = address_map.find(resource.address);
            if (it != address_map.end()) {
                std::cout << "  - Resource " << resource.id << " moved from " << resource.address << " to " << it->second << std::endl;
                resource.address = it->second;
            }
        }
    }
    std::cout << "---------------------------------\n";
}

void GpuMemorySimulator::print_memory_layout() const {
    allocator->print_status();
}

void GpuMemorySimulator::print_resource_list() const {
    std::cout << "\n--- Current GPU Resources ---\n";
    if (resources.empty()) {
        std::cout << "  (No resources allocated)\n";
    } else {
        for (const auto& pair : resources) {
            const auto& res = pair.second;
            std::cout << "  - ID: " << res.id << ", Name: '" << res.name
                      << "', Type: " << (res.type == GpuResourceType::TEXTURE ? "Texture" : "Buffer")
                      << ", Size: " << res.size << ", Address: " << res.address << std::endl;
        }
    }
    std::cout << "-----------------------------\n";
}

Profiler& GpuMemorySimulator::get_profiler() {
    return profiler;
}

