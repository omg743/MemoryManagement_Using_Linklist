#pragma once

#include <cstddef>

enum class AllocationStrategy {
    FirstFit = 1,
    BestFit = 2,
    WorstFit = 3
};

class MemoryAllocator {
public:
    explicit MemoryAllocator(std::size_t total_memory_kb);
    ~MemoryAllocator();

    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    int allocate(std::size_t request_size_kb, AllocationStrategy strategy);
    bool deallocate(int block_id);
    void reset();
    void getStatistics(std::size_t& total_free,
                       std::size_t& total_allocated,
                       std::size_t& internal_fragmentation,
                       double& external_fragmentation_percent,
                       double& utilization_percent) const;
    void displayMemoryState() const;

private:
    struct Block {
        int id;
        std::size_t start_address;
        std::size_t size;
        std::size_t requested_size;
        bool is_free;
        Block* previous;
        Block* next;

        Block(int block_id, std::size_t start, std::size_t block_size,
              std::size_t requested_size_kb, bool free);
    };

    Block* head_;
    std::size_t total_memory_;
    int next_id_;

    static std::size_t alignSize(std::size_t size);
    Block* findFirstFit(std::size_t aligned_size) const;
    Block* findBestFit(std::size_t aligned_size) const;
    Block* findWorstFit(std::size_t aligned_size) const;
};
