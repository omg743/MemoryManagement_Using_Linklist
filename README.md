# CS 6173: Memory Allocator Using a Doubly Linked Free List

| | |
|---|---|
| Course | Advanced Data Structure Laboratory |
| Assignment | Lab Assignment V / Q21 |
| Institute | National Institute of Technology Rourkela |
| Department | Computer Science and Engineering |
| Course Instructor | Prof. Bibhudatta Sahoo |
| Submitted by | Gosavi Omgiri Sudam |
| Roll Number | 226CS1021 |
| Branch | Computer Science |
| Semester | Autumn 2026 |
| Submission Date | October 29, 2026 |

## Problem Statement

Dynamic memory allocation can waste memory through internal fragmentation,
where allocated blocks contain unused aligned space, and external fragmentation,
where scattered free gaps are too small for incoming requests. This project
simulates **1024 KB** of memory and tracks free and allocated regions using a
doubly linked list.

The implementation provides:

- First Fit allocation
- Best Fit allocation
- Worst Fit allocation
- 4 KB block alignment
- Block splitting
- Neighbor coalescing
- Internal, external, and memory-utilization metrics
- Allocation-policy benchmarking

These mechanisms are used in operating-system kernels, C runtime heap managers
such as `malloc`/`free`, database storage buffers, and memory-constrained
embedded systems.

## Doubly Linked List Design

Each memory block contains:

- Block ID
- Start address
- Block size
- Requested size
- Free/allocated status
- Previous block pointer
- Next block pointer

A doubly linked list supports direct neighbor access during deallocation and
coalescing. It also avoids shifting a large contiguous array when blocks are
split or merged.

Benefits include:

- **O(1) forward coalescing** through `next`
- **O(1) backward coalescing** through `previous`
- **O(1) block splitting** through pointer rewiring
- A memory invariant: the sum of all block capacities remains 1024 KB

For this C++ implementation, block metadata is stored in heap-allocated nodes
rather than in-band memory headers.

## Allocation Algorithm

For a requested size, the allocator:

1. Rejects zero-sized requests or requests larger than total memory.
2. Aligns the request to 4 KB.
3. Searches the block list for a free block large enough for the request.
4. Applies the selected allocation policy:
   - **First Fit:** selects the first suitable block.
   - **Best Fit:** selects the smallest suitable block.
   - **Worst Fit:** selects the largest suitable block.
5. Splits the target block when its size exceeds the aligned request.
6. Marks the allocated portion and returns a unique block ID.

## Deallocation and Coalescing Algorithm

For a valid allocated block ID:

1. Mark the block as free.
2. Reset its ID and requested size.
3. Merge with the next free neighbor, if present.
4. Merge with the previous free neighbor, if present.
5. Update neighboring pointers and block sizes.

Coalescing keeps the list compact and prevents already-freed neighboring memory
from remaining separated.

## Fragmentation and Utilization

The implementation reports:

- **Internal fragmentation:** aligned allocated size minus requested size
- **External fragmentation:**

  `100 * (1 - largest_free_block / total_free_memory)`

- **Memory utilization:**

  `100 * total_allocated_size / total_memory`

Internal fragmentation is caused by alignment. External fragmentation measures
how much free memory is unusable for a large contiguous request because it is
distributed across smaller gaps.

## Complexity Analysis

| Operation | Best Case | Average Case | Worst Case | Space |
|---|---:|---:|---:|---:|
| First Fit allocation | O(1) | O(n) | O(n) | O(1) |
| Best Fit allocation | O(n) | O(n) | O(n) | O(1) |
| Worst Fit allocation | O(n) | O(n) | O(n) | O(1) |
| Deallocation by ID | O(1) | O(n) | O(n) | O(1) |
| Block splitting | O(1) | O(1) | O(1) | O(1) |
| Coalescing | O(1) | O(1) | O(1) | O(1) |
| Fragmentation calculation | O(n) | O(n) | O(n) | O(1) |

The complete block structure uses O(n) metadata for n active or free blocks.
There is no recursive work in allocation, splitting, or coalescing.

## Comparative Analysis

A balanced search tree can improve Best-Fit and Worst-Fit searches from O(n) to
O(log F), where F is the number of free blocks. However, it increases
implementation and constant-factor overhead. Coalescing a neighboring block
also requires deleting and reinserting tree entries, changing merge cost from
O(1) to O(log F) unless separate boundary-link structures are maintained.

The doubly linked list is simpler and provides direct O(1) splitting/coalescing
when a target block is already known.

## Benchmark Results

The assignment workload used request sizes:

```text
64, 128, 256, 32, 100, 50, 200, 80 KB
```

Every other allocated block was deallocated, then a 70 KB allocation was
performed for each policy.

The assignment discussion reported approximately:

| Allocation Policy | Utilization | Internal Fragmentation | External Fragmentation |
|---|---:|---:|---:|
| First Fit | 48.24% | 6 KB total | 52.88% |
| Best Fit | 48.24% | 6 KB total | 45.16% |
| Worst Fit | 48.24% | 6 KB total | 61.22% |

The observations indicate that 4 KB alignment kept internal fragmentation
small and constant. Best Fit had the lowest external fragmentation but could
create tiny unusable shards. Worst Fit left larger gaps but had the highest
external fragmentation for this workload.

## Limitations and Possible Improvements

- Allocation search is O(n) for Best Fit and Worst Fit.
- Deallocation searches by ID in O(n).
- No explicit free list skips allocated blocks during searches.
- No memory compaction is performed.
- Separate heap nodes add structural metadata.
- The prototype is not thread-safe.

Possible improvements include:

- An ID-to-block hash map or direct handles for O(1) deallocation lookup
- An explicit free list
- Segregated free lists or size buckets
- In-band block headers or boundary tags
- Thread synchronization for concurrent allocations
- Memory compaction

## Project Structure

```text
src/
  main.cpp             Interactive menu and application entry point
  MemoryAllocator.hpp  Allocator interface
  MemoryAllocator.cpp  Doubly linked list implementation
  Benchmark.hpp        Benchmark interface
  Benchmark.cpp        Allocation-policy benchmark
```

## Build

```powershell
cmake -S . -B build
cmake --build build
```

## Run

```powershell
.\build\memory_allocator.exe
```

The interactive menu supports allocation, deallocation, strategy selection,
memory-state display, benchmarking, reset, and exit.
