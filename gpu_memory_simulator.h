#ifndef GPU_MEMORY_SIMULATOR_H
#define GPU_MEMORY_SIMULATOR_H

#include "memoryAllocator.h"
#include "profiler.h"
#include <string>
#include <map>

// Enum for different GPU resource types
enum class GpuResourceType {
    TEXTURE,
    BUFFER,
    SHADER
};

// Represents a resource allocated in GPU memory
struct GpuResource {
    unsigned int id;
    std::string name;
    GpuResourceType type;
    size_t size;
    size_t address;
};

class GpuMemorySimulator {
public:
    GpuMemorySimulator(AllocationStrategy strategy, size_t total_memory, size_t slab_size = 0);

    // Simplified OpenGL/DirectX-like API calls
    unsigned int create_texture(const std::string& name, size_t size);
    unsigned int create_buffer(const std::string& name, size_t size);
    void release_resource(unsigned int resource_id);

    // Management functions
    void run_defragmentation();
    void print_memory_layout() const;
    void print_resource_list() const;
    Profiler& get_profiler();

private:
    std::unique_ptr<IMemoryAllocator> allocator;
    std::map<unsigned int, GpuResource> resources;
    unsigned int next_resource_id = 1;
    Profiler profiler;
};

#endif // GPU_MEMORY_SIMULATOR_H

