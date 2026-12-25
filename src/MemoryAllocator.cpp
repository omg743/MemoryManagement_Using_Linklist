#include "MemoryAllocator.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

namespace {
constexpr std::size_t AlignmentKb = 4;
}

MemoryAllocator::Block::Block(int block_id, std::size_t start,
                              std::size_t block_size,
                              std::size_t requested_size_kb, bool free)
    : id(block_id),
      start_address(start),
      size(block_size),
      requested_size(requested_size_kb),
      is_free(free),
      previous(nullptr),
      next(nullptr) {}

MemoryAllocator::MemoryAllocator(std::size_t total_memory_kb)
    : head_(new Block(-1, 0, total_memory_kb, 0, true)),
      total_memory_(total_memory_kb),
      next_id_(1) {}

MemoryAllocator::~MemoryAllocator() {
    Block* current = head_;
    while (current != nullptr) {
        Block* following = current->next;
        delete current;
        current = following;
    }
}

std::size_t MemoryAllocator::alignSize(std::size_t size) {
    if (size == 0) {
        return AlignmentKb;
    }
    return ((size + AlignmentKb - 1) / AlignmentKb) * AlignmentKb;
}

MemoryAllocator::Block* MemoryAllocator::findFirstFit(
    std::size_t aligned_size) const {
    Block* current = head_;
    while (current != nullptr) {
        if (current->is_free && current->size >= aligned_size) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

MemoryAllocator::Block* MemoryAllocator::findBestFit(
    std::size_t aligned_size) const {
    Block* current = head_;
    Block* best = nullptr;
    while (current != nullptr) {
        if (current->is_free && current->size >= aligned_size &&
            (best == nullptr || current->size < best->size)) {
            best = current;
        }
        current = current->next;
    }
    return best;
}

MemoryAllocator::Block* MemoryAllocator::findWorstFit(
    std::size_t aligned_size) const {
    Block* current = head_;
    Block* worst = nullptr;
    while (current != nullptr) {
        if (current->is_free && current->size >= aligned_size &&
            (worst == nullptr || current->size > worst->size)) {
            worst = current;
        }
        current = current->next;
    }
    return worst;
}

int MemoryAllocator::allocate(std::size_t request_size_kb,
                              AllocationStrategy strategy) {
    if (request_size_kb == 0 || request_size_kb > total_memory_) {
        return -1;
    }

    const std::size_t aligned_size = alignSize(request_size_kb);
    Block* target = nullptr;

    switch (strategy) {
        case AllocationStrategy::FirstFit:
            target = findFirstFit(aligned_size);
            break;
        case AllocationStrategy::BestFit:
            target = findBestFit(aligned_size);
            break;
        case AllocationStrategy::WorstFit:
            target = findWorstFit(aligned_size);
            break;
    }

    if (target == nullptr) {
        return -1;
    }

    if (target->size > aligned_size) {
        const std::size_t remaining_size = target->size - aligned_size;
        Block* free_block =
            new Block(-1, target->start_address + aligned_size,
                      remaining_size, 0, true);
        free_block->next = target->next;
        free_block->previous = target;
        if (target->next != nullptr) {
            target->next->previous = free_block;
        }
        target->next = free_block;
        target->size = aligned_size;
    }

    const int assigned_id = next_id_++;
    target->id = assigned_id;
    target->requested_size = request_size_kb;
    target->is_free = false;
    return assigned_id;
}

bool MemoryAllocator::deallocate(int block_id) {
    if (block_id <= 0) {
        return false;
    }

    Block* current = head_;
    while (current != nullptr && current->id != block_id) {
        current = current->next;
    }
    if (current == nullptr || current->is_free) {
        return false;
    }

    current->is_free = true;
    current->id = -1;
    current->requested_size = 0;

    if (current->next != nullptr && current->next->is_free) {
        Block* next_block = current->next;
        current->size += next_block->size;
        current->next = next_block->next;
        if (next_block->next != nullptr) {
            next_block->next->previous = current;
        }
        delete next_block;
    }

    if (current->previous != nullptr && current->previous->is_free) {
        Block* previous_block = current->previous;
        previous_block->size += current->size;
        previous_block->next = current->next;
        if (current->next != nullptr) {
            current->next->previous = previous_block;
        }
        delete current;
    }

    return true;
}

void MemoryAllocator::reset() {
    Block* current = head_;
    while (current != nullptr) {
        Block* following = current->next;
        delete current;
        current = following;
    }
    head_ = new Block(-1, 0, total_memory_, 0, true);
    next_id_ = 1;
}

void MemoryAllocator::getStatistics(
    std::size_t& total_free, std::size_t& total_allocated,
    std::size_t& internal_fragmentation,
    double& external_fragmentation_percent,
    double& utilization_percent) const {
    total_free = 0;
    total_allocated = 0;
    internal_fragmentation = 0;
    std::size_t largest_free_block = 0;

    Block* current = head_;
    while (current != nullptr) {
        if (current->is_free) {
            total_free += current->size;
            largest_free_block = std::max(largest_free_block, current->size);
        } else {
            total_allocated += current->size;
            internal_fragmentation += current->size - current->requested_size;
        }
        current = current->next;
    }

    external_fragmentation_percent =
        total_free == 0
            ? 0.0
            : (1.0 - static_cast<double>(largest_free_block) / total_free) *
                  100.0;
    utilization_percent =
        (static_cast<double>(total_allocated) / total_memory_) * 100.0;
}

void MemoryAllocator::displayMemoryState() const {
    using std::cout;
    using std::left;
    using std::setw;

    cout << "\n" << left << setw(8) << "ID"
         << setw(16) << "Range"
         << setw(10) << "Size"
         << setw(10) << "Req"
         << setw(10) << "Internal"
         << setw(8) << "Status" << "\n";
    cout << std::string(62, '-') << "\n";

    Block* current = head_;
    while (current != nullptr) {
        const std::string id =
            current->is_free ? "FREE" : std::to_string(current->id);
        const std::string range =
            "[" + std::to_string(current->start_address) + "-" +
            std::to_string(current->start_address + current->size - 1) + "]";
        const std::string requested =
            current->is_free ? "-" : std::to_string(current->requested_size);
        const std::string internal =
            current->is_free
                ? "-"
                : std::to_string(current->size - current->requested_size);

        cout << left << setw(8) << id
             << setw(16) << range
             << setw(10) << current->size
             << setw(10) << requested
             << setw(10) << internal
             << setw(8) << (current->is_free ? "Free" : "Alloc") << "\n";
        current = current->next;
    }

    cout << std::string(62, '-') << "\n";
    std::size_t total_free = 0;
    std::size_t total_allocated = 0;
    std::size_t internal_fragmentation = 0;
    double external_fragmentation = 0.0;
    double utilization = 0.0;
    getStatistics(total_free, total_allocated, internal_fragmentation,
                  external_fragmentation, utilization);

    cout << std::fixed << std::setprecision(2);
    cout << "Total: " << total_memory_ << " KB | Alloc: " << total_allocated
         << " KB | Free: " << total_free << " KB\n";
    cout << "Int Frag: " << internal_fragmentation
         << " KB | Ext Frag: " << external_fragmentation
         << "% | Util: " << utilization << "%\n";
}
