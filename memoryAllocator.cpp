#include "memory_allocator.h"
#include <iostream>
#include <cmath>
#include <numeric>
#include <algorithm>
#include <iomanip>

// --- Helper Functions ---
// Function to find the next power of 2, essential for the Buddy Allocator.
static size_t next_power_of_2(size_t n) {
    if (n == 0) return 1;
    size_t p = 1;
    while (p < n) {
        p <<= 1; // Left shift to multiply by 2
    }
    return p;
}

// --- Buddy Allocator Implementation ---

// Constructor: Initializes the allocator with a total size, rounding up to the nearest power of 2.
BuddyAllocator::BuddyAllocator(size_t size) : total_size(next_power_of_2(size)) {
    // Determine the maximum number of levels needed.
    size_t max_level = (size_t)log2(total_size);
    free_lists.resize(max_level + 1);
    // Initially, there is one large free block of the total size at the highest level.
    free_lists[max_level].push_back(0);
    std::cout << "Buddy Allocator initialized with " << total_size << " bytes." << std::endl;
}

// Calculates the level required for a given allocation size.
size_t BuddyAllocator::get_level(size_t size) const {
    if (size == 0) return 0;
    // The level corresponds to the power of 2 that can contain the size.
    return static_cast<size_t>(std::ceil(std::log2(next_power_of_2(size))));
}

// Allocates a block of memory.
std::optional<size_t> BuddyAllocator::allocate(size_t size) {
    if (size == 0 || size > total_size) return std::nullopt;

    size_t required_level = get_level(size);
    size_t max_level = free_lists.size() - 1;
    
    // Find the smallest available free block that is large enough.
    size_t level_to_alloc = -1;
    for (size_t i = required_level; i <= max_level; ++i) {
        if (!free_lists[i].empty()) {
            level_to_alloc = i;
            break;
        }
    }

    if (level_to_alloc == (size_t)-1) {
        return std::nullopt; // Not enough contiguous memory.
    }

    // Get the address of the block to be allocated.
    size_t block_address = free_lists[level_to_alloc].front();
    free_lists[level_to_alloc].pop_front();

    // If the found block is larger than required, split it until the correct size is reached.
    while (level_to_alloc > required_level) {
        level_to_alloc--;
        size_t block_size = 1 << level_to_alloc;
        size_t buddy_address = block_address + block_size;
        // Add the second half (the "buddy") to the free list at the lower level.
        free_lists[level_to_alloc].push_back(buddy_address);
    }

    // Record the allocation.
    allocated_blocks[block_address] = 1 << required_level;
    return block_address;
}

// Deallocates a block of memory.
void BuddyAllocator::deallocate(size_t start_address) {
    auto it = allocated_blocks.find(start_address);
    if (it == allocated_blocks.end()) {
        std::cerr << "Warning: Attempted to deallocate non-existent or invalid block at address " << start_address << std::endl;
        return;
    }

    size_t size = it->second;
    allocated_blocks.erase(it);
    size_t level = get_level(size);
    // Attempt to merge the freed block with its buddy.
    merge(start_address, level);
}

// Recursively merges free buddies into larger blocks.
void BuddyAllocator::merge(size_t address, size_t level) {
    size_t max_level = free_lists.size() - 1;
    while (level < max_level) {
        size_t block_size = 1 << level;
        // The buddy's address can be found by XORing the address with the block size.
        size_t buddy_address = address ^ block_size;

        auto& list = free_lists[level];
        auto it = std::find(list.begin(), list.end(), buddy_address);

        if (it != list.end()) {
            // Buddy is free, so merge them.
            list.erase(it);
            address = std::min(address, buddy_address); // The new block takes the lower address.
            level++;
        } else {
            // Buddy is not free, so we can't merge any further up the tree.
            break;
        }
    }
    // Add the (potentially merged) block to the appropriate free list.
    free_lists[level].push_back(address);
}

// Defragmentation for a buddy system is non-trivial and often not performed.
std::map<size_t, size_t> BuddyAllocator::defragment() {
    std::cout << "Defragmentation is complex for Buddy Allocator and not implemented in this simulation." << std::endl;
    std::cout << "A full defrag would require moving memory and invalidating pointers, which is highly disruptive." << std::endl;
    return {};
}

// Prints a summary of the current memory state.
void BuddyAllocator::print_status() const {
    std::cout << "\n--- Buddy Allocator Status ---\n";
    std::cout << "Total Size: " << total_size << " bytes\n";
    size_t total_allocated = 0;
    for(const auto& block : allocated_blocks) {
        total_allocated += block.second;
    }
    std::cout << "Allocated: " << total_allocated << " bytes\n";
    std::cout << "Fragmentation: " << std::fixed << std::setprecision(2) << get_fragmentation() * 100.0 << "%\n";
    
    std::cout << "Allocated Blocks:\n";
    if (allocated_blocks.empty()) {
        std::cout << "  (None)\n";
    } else {
        for (const auto& pair : allocated_blocks) {
            std::cout << "  - Address: " << pair.first << ", Size: " << pair.second << "\n";
        }
    }

    std::cout << "Free Lists:\n";
    for (size_t i = 0; i < free_lists.size(); ++i) {
        if (!free_lists[i].empty()) {
            std::cout << "  Level " << i << " (Size " << (1 << i) << "): " << free_lists[i].size() << " blocks\n";
        }
    }
    std::cout << "---------------------------------\n";
}

// Calculates external fragmentation.
double BuddyAllocator::get_fragmentation() const {
    if (allocated_blocks.empty()) return 0.0;
    
    size_t largest_free_block = 0;
    for (int i = free_lists.size() - 1; i >= 0; --i) {
        if (!free_lists[i].empty()) {
            largest_free_block = 1 << i;
            break;
        }
    }
    
    size_t total_free = 0;
    for(size_t i = 0; i < free_lists.size(); ++i) {
        total_free += free_lists[i].size() * (1 << i);
    }

    if (total_free == 0) return 0.0;

    // Fragmentation = 1 - (largest free block / total free memory)
    return 1.0 - (double)largest_free_block / (double)total_free;
}


// --- Slab Allocator Implementation ---

// Constructor: Divides the total memory into fixed-size slabs.
SlabAllocator::SlabAllocator(size_t size, size_t s_size) : total_size(size), slab_size(s_size) {
    if (slab_size == 0) throw std::invalid_argument("Slab size cannot be zero.");
    slots_per_slab = slab_size; // For simplicity, 1-byte slots in this simulation.
    size_t num_slabs = (total_size + slab_size - 1) / slab_size;
    slabs.resize(num_slabs);

    for (size_t i = 0; i < num_slabs; ++i) {
        slabs[i].start_address = i * slab_size;
        slabs[i].free_slots.resize(slots_per_slab, true); // All slots are initially free.
    }
    std::cout << "Slab Allocator initialized with " << total_size << " bytes (" << num_slabs << " slabs of " << slab_size << " bytes each)." << std::endl;
}

// Allocates a slot within a slab.
std::optional<size_t> SlabAllocator::allocate(size_t size) {
    if (size > slab_size) {
        std::cerr << "Error: Allocation size (" << size << ") is larger than slab size (" << slab_size << ")." << std::endl;
        return std::nullopt;
    }

    // Find the first available slab with a free slot.
    for (size_t i = 0; i < slabs.size(); ++i) {
        for (size_t j = 0; j < slots_per_slab; ++j) {
            if (slabs[i].free_slots[j]) {
                slabs[i].free_slots[j] = false;
                size_t address = slabs[i].start_address + j;
                allocated_slots[address] = {i, j};
                return address;
            }
        }
    }

    return std::nullopt; // No free slots anywhere.
}

// Deallocates a slot.
void SlabAllocator::deallocate(size_t start_address) {
    auto it = allocated_slots.find(start_address);
    if (it == allocated_slots.end()) {
        std::cerr << "Warning: Attempted to deallocate invalid slab slot at address " << start_address << std::endl;
        return;
    }
    
    size_t slab_idx = it->second.first;
    size_t slot_idx = it->second.second;
    
    slabs[slab_idx].free_slots[slot_idx] = true; // Mark the slot as free again.
    allocated_slots.erase(it);
}

// Defragmentation is not applicable as slabs are fixed-size and don't move.
std::map<size_t, size_t> SlabAllocator::defragment() {
    std::cout << "Defragmentation is not applicable for a fixed-size Slab Allocator." << std::endl;
    return {};
}

// Prints a visual summary of slab usage.
void SlabAllocator::print_status() const {
    std::cout << "\n--- Slab Allocator Status ---\n";
    std::cout << "Total Size: " << total_size << ", Slab Size: " << slab_size << "\n";
    size_t total_allocated = allocated_slots.size();
    std::cout << "Allocated Slots: " << total_allocated << " / " << (slabs.size() * slots_per_slab) << "\n";

    for (size_t i = 0; i < slabs.size(); ++i) {
        std::cout << "  Slab " << i << " (Addr: " << slabs[i].start_address << "): [";
        size_t used_slots = 0;
        for (size_t j = 0; j < slots_per_slab; ++j) {
            if (!slabs[i].free_slots[j]) {
                used_slots++;
            }
        }
        // Create a simple visual bar for slab usage.
        double usage = (double)used_slots / slots_per_slab * 10.0;
        for(int k = 0; k < 10; ++k) {
            std::cout << (k < usage ? "#" : ".");
        }
        std::cout << "] " << used_slots << "/" << slots_per_slab << " used\n";
    }
    std::cout << "---------------------------------\n";
}

// Slab allocators have no external fragmentation, only internal.
double SlabAllocator::get_fragmentation() const {
    // This simulation doesn't track internal fragmentation, so we return 0.
    // A more detailed implementation would calculate wasted space within each allocated slot.
    return 0.0; 
}


// --- Factory Function ---

// Creates and returns the appropriate allocator based on the chosen strategy.
std::unique_ptr<IMemoryAllocator> create_allocator(AllocationStrategy strategy, size_t total_size, size_t slab_size) {
    switch (strategy) {
        case AllocationStrategy::BUDDY:
            return std::make_unique<BuddyAllocator>(total_size);
        case AllocationStrategy::SLAB:
            return std::make_unique<SlabAllocator>(total_size, slab_size);
        default:
            throw std::invalid_argument("Unknown allocation strategy");
    }
}

