#include "Benchmark.hpp"

#include "MemoryAllocator.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {
constexpr std::size_t TotalMemoryKb = 1024;
}

void runBenchmark() {
    const std::vector<AllocationStrategy> strategies = {
        AllocationStrategy::FirstFit,
        AllocationStrategy::BestFit,
        AllocationStrategy::WorstFit};
    const std::vector<std::string> names = {"First", "Best", "Worst"};
    const std::vector<std::size_t> request_sizes = {
        64, 128, 256, 32, 100, 50, 200, 80};

    std::cout << "\n" << std::left << std::setw(10) << "Strategy"
              << std::setw(12) << "Util(%)"
              << std::setw(14) << "IntFrag(KB)"
              << std::setw(14) << "ExtFrag(%)" << "\n";
    std::cout << std::string(50, '-') << "\n";

    for (std::size_t i = 0; i < strategies.size(); ++i) {
        MemoryAllocator simulator(TotalMemoryKb);
        std::vector<int> allocated_ids;
        for (std::size_t request_size : request_sizes) {
            const int id = simulator.allocate(request_size, strategies[i]);
            if (id != -1) {
                allocated_ids.push_back(id);
            }
        }
        for (std::size_t index = 0; index < allocated_ids.size(); index += 2) {
            simulator.deallocate(allocated_ids[index]);
        }
        simulator.allocate(70, strategies[i]);

        std::size_t total_free = 0;
        std::size_t total_allocated = 0;
        std::size_t internal_fragmentation = 0;
        double external_fragmentation = 0.0;
        double utilization = 0.0;
        simulator.getStatistics(total_free, total_allocated,
                                internal_fragmentation,
                                external_fragmentation, utilization);

        std::cout << std::left << std::setw(10) << names[i]
                  << std::setw(12) << std::fixed << std::setprecision(2)
                  << utilization
                  << std::setw(14) << internal_fragmentation
                  << std::setw(14) << external_fragmentation << "\n";
    }
    std::cout << std::string(50, '-') << "\n";
}
