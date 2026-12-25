#include "Benchmark.hpp"
#include "MemoryAllocator.hpp"

#include <iostream>

namespace {
constexpr std::size_t TotalMemoryKb = 1024;

const char* strategyName(AllocationStrategy strategy) {
    switch (strategy) {
        case AllocationStrategy::FirstFit:
            return "First";
        case AllocationStrategy::BestFit:
            return "Best";
        case AllocationStrategy::WorstFit:
            return "Worst";
    }
    return "Unknown";
}
}

int main() {
    MemoryAllocator allocator(TotalMemoryKb);
    AllocationStrategy current_strategy = AllocationStrategy::FirstFit;
    int choice = 0;

    do {
        std::cout << "\n[1]Allocation [2]Deallocation [3]Strategy("
                  << strategyName(current_strategy)
                  << ") [4]View_Memory [5]Performance [6]Reset [0]Exit\n> ";

        if (!(std::cin >> choice)) {
            break;
        }

        switch (choice) {
            case 1: {
                std::size_t size_kb = 0;
                std::cout << "Size (KB): ";
                std::cin >> size_kb;
                const int id = allocator.allocate(size_kb, current_strategy);
                std::cout << (id != -1
                                  ? "Allocated ID: " + std::to_string(id) + "\n"
                                  : "Allocation failed\n");
                break;
            }
            case 2: {
                int id = 0;
                std::cout << "Block ID: ";
                std::cin >> id;
                if (allocator.deallocate(id)) {
                    std::cout << "Freed ID: " << id << "\n";
                } else {
                    std::cout << "Invalid ID\n";
                }
                break;
            }
            case 3: {
                int strategy = 0;
                std::cout << "[1]First [2]Best [3]Worst: ";
                std::cin >> strategy;
                if (strategy >= 1 && strategy <= 3) {
                    current_strategy =
                        static_cast<AllocationStrategy>(strategy);
                } else {
                    std::cout << "Invalid strategy\n";
                }
                break;
            }
            case 4:
                allocator.displayMemoryState();
                break;
            case 5:
                runBenchmark();
                break;
            case 6:
                allocator.reset();
                std::cout << "Reset complete\n";
                break;
            case 0:
                break;
            default:
                std::cout << "Invalid choice\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
