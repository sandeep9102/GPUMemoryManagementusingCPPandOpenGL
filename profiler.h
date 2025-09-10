#ifndef PROFILER_H
#define PROFILER_H

#include <chrono>
#include <cstddef>

class Profiler {
public:
    explicit Profiler(size_t total_memory);

    void start_allocation_timer();
    void stop_allocation_timer();
    
    void start_defrag_timer();
    void stop_defrag_timer();

    void record_allocation(size_t size);
    void record_deallocation(size_t size);
    void record_failed_allocation();
    
    void print_report() const;

private:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;
    using Duration = std::chrono::duration<double, std::milli>;

    size_t total_memory;
    size_t allocated_memory = 0;
    
    size_t allocation_count = 0;
    size_t failed_allocation_count = 0;
    size_t deallocation_count = 0;

    TimePoint allocation_start_time;
    Duration total_allocation_time{0};

    TimePoint defrag_start_time;
    Duration total_defrag_time{0};
    size_t defrag_runs = 0;
};

#endif // PROFILER_H

