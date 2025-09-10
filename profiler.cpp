#include "profiler.h"
#include <iostream>
#include <iomanip>

Profiler::Profiler(size_t total_mem) : total_memory(total_mem) {}

void Profiler::start_allocation_timer() {
    allocation_start_time = Clock::now();
}

void Profiler::stop_allocation_timer() {
    auto end_time = Clock::now();
    total_allocation_time += (end_time - allocation_start_time);
}

void Profiler::start_defrag_timer() {
    defrag_start_time = Clock::now();
}

void Profiler::stop_defrag_timer() {
    auto end_time = Clock::now();
    total_defrag_time += (end_time - defrag_start_time);
    defrag_runs++;
}

void Profiler::record_allocation(size_t size) {
    allocation_count++;
    allocated_memory += size;
}

void Profiler::record_deallocation(size_t size) {
    deallocation_count++;
    allocated_memory -= size;
}

void Profiler::record_failed_allocation() {
    failed_allocation_count++;
}

void Profiler::print_report() const {
    std::cout << "\n--- Performance Profiler Report ---\n";
    std::cout << std::fixed << std::setprecision(4);

    // Memory Usage
    std::cout << "Memory Usage:\n";
    std::cout << "  - Total Memory:      " << total_memory << " bytes\n";
    std::cout << "  - Currently Allocated: " << allocated_memory << " bytes\n";
    double usage_percent = (total_memory > 0) ? (static_cast<double>(allocated_memory) / total_memory) * 100.0 : 0.0;
    std::cout << "  - Usage Percentage:  " << std::setprecision(2) << usage_percent << "%\n\n";

    // Allocation Statistics
    std::cout << "Allocation Statistics:\n";
    std::cout << "  - Successful Allocations: " << allocation_count << "\n";
    std::cout << "  - Failed Allocations:     " << failed_allocation_count << "\n";
    std::cout << "  - Deallocations:          " << deallocation_count << "\n\n";

    // Timings
    std::cout << "Performance Timings:\n";
    std::cout << "  - Total Alloc Time: " << total_allocation_time.count() << " ms\n";
    if (allocation_count > 0) {
        std::cout << "  - Avg Alloc Time:   " << total_allocation_time.count() / allocation_count << " ms\n";
    }

    if (defrag_runs > 0) {
        std::cout << "  - Defrag Runs:      " << defrag_runs << "\n";
        std::cout << "  - Total Defrag Time: " << total_defrag_time.count() << " ms\n";
        std::cout << "  - Avg Defrag Time:   " << total_defrag_time.count() / defrag_runs << " ms\n";
    } else {
        std::cout << "  - No defragmentation runs recorded.\n";
    }

    std::cout << "-------------------------------------\n";
}

