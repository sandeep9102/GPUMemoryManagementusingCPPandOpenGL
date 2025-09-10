#ifndef MEMORY_ALLOCATOR_H
#define MEMORY_ALLOCATOR_H

#include <vector>
#include <cstddef>
#include <memory>
#include <string>
#include <list>
#include <map>
#include <optional>

// Enum for different allocation strategies
enum class AllocationStrategy {
    BUDDY,
    SLAB
};

// Represents a block of memory, used for defragmentation reporting
struct MemoryBlock {
    size_t start_address;
    size_t size;
};


// Interface for all memory allocators
class IMemoryAllocator {
public:
    virtual ~IMemoryAllocator() = default;
    
    // Allocates a block of memory of a given size
    virtual std::optional<size_t> allocate(size_t size) = 0;
    
    // Deallocates a memory block starting at a specific address
    virtual void deallocate(size_t start_address) = 0;
    
    // Performs defragmentation and returns a map of old addresses to new addresses
    virtual std::map<size_t, size_t> defragment() = 0;
    
    // Prints the current status of the memory pool to the console
    virtual void print_status() const = 0;
    
    // Calculates and returns the current fragmentation percentage
    virtual double get_fragmentation() const = 0;
    
    // Returns the total size of the memory pool
    virtual size_t get_total_size() const = 0;
};

// Buddy Allocator implementation
class BuddyAllocator : public IMemoryAllocator {
public:
    explicit BuddyAllocator(size_t total_size);
    std::optional<size_t> allocate(size_t size) override;
    void deallocate(size_t start_address) override;
    std::map<size_t, size_t> defragment() override;
    void print_status() const override;
    double get_fragmentation() const override;
    size_t get_total_size() const override { return total_size; }

private:
    size_t total_size;
    std::vector<std::list<size_t>> free_lists; // Stores free blocks at each level
    std::map<size_t, size_t> allocated_blocks; // start_address -> size
    
    size_t get_level(size_t size) const;
    void merge(size_t address, size_t level);
};

// Slab Allocator implementation
class SlabAllocator : public IMemoryAllocator {
public:
    SlabAllocator(size_t total_size, size_t slab_size);
    std::optional<size_t> allocate(size_t size) override;
    void deallocate(size_t start_address) override;
    std::map<size_t, size_t> defragment() override;
    void print_status() const override;
    double get_fragmentation() const override;
    size_t get_total_size() const override { return total_size; }

private:
    struct Slab {
        std::vector<bool> free_slots;
        size_t start_address;
    };

    size_t total_size;
    size_t slab_size;
    size_t slots_per_slab;
    std::vector<Slab> slabs;
    std::map<size_t, std::pair<size_t, size_t>> allocated_slots; // address -> {slab_idx, slot_idx}
};


// Factory to create an allocator based on strategy
std::unique_ptr<IMemoryAllocator> create_allocator(AllocationStrategy strategy, size_t total_size, size_t slab_size = 64);

#endif // MEMORY_ALLOCATOR_H

