
# AtomicQueue

A high-performance, wait-free **Single-Producer Single-Consumer (SPSC)** ring buffer implemented in **C++20**. 

`AtomicQueue` is designed for ultra-low latency scenarios where thread synchronization overhead must be minimized. It leverages modern C++ features and hardware-aware optimizations to achieve nanosecond-level throughput.

## 🚀 Key Features

* **Wait-Free Operations:** Guaranteed progress for both producer and consumer threads without the use of locks or mutexes.
* **Cache-Line Alignment:** Utilizes `alignas(64)` on internal pointers to eliminate **False Sharing**, ensuring threads don't contend for the same cache line.
* **C++20 Atomics:** Fine-grained memory ordering using `std::memory_order_acquire` and `std::memory_order_release` for optimal hardware synchronization.
* **Zero-Copy Design:** Template-based implementation to minimize memory bandwidth overhead during data exchange.
* **Power-of-Two Optimization:** Uses bitwise masking (`& (Capacity - 1)`) instead of the modulo operator for faster index wrapping.

## 📊 Performance

On an **Arch Linux** system using **GCC 15**, the queue achieves the following benchmarks:

| Metric | Result |
| :--- | :--- |
| **Throughput** | **~71.2 Million ops/sec** |
| **Average Latency** | **~14.04 nanoseconds** |
| **Elements Processed** | 1,000,000 (verified via checksum) |

## 🛠️ Build & Run

### Prerequisites
* CMake 3.15+
* C++20 compliant compiler (GCC 13+, Clang 15+)

### Commands
```bash
# Configure the project
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build the demo
cmake --build build --parallel

# Run the performance test
./build/atomic_queue_demo
```
# AtomicQueue

A high-performance, wait-free **Single-Producer Single-Consumer (SPSC)** ring buffer implemented in **C++20**. 

`AtomicQueue` is designed for ultra-low latency scenarios where thread synchronization overhead must be minimized. It leverages modern C++ features and hardware-aware optimizations to achieve nanosecond-level throughput.

## 🚀 Key Features

* **Wait-Free Operations:** Guaranteed progress for both producer and consumer threads without the use of locks or mutexes.
* **Cache-Line Alignment:** Utilizes `alignas(64)` on internal pointers to eliminate **False Sharing**, ensuring threads don't contend for the same cache line.
* **C++20 Atomics:** Fine-grained memory ordering using `std::memory_order_acquire` and `std::memory_order_release` for optimal hardware synchronization.
* **Zero-Copy Design:** Template-based implementation to minimize memory bandwidth overhead during data exchange.
* **Power-of-Two Optimization:** Uses bitwise masking (`& (Capacity - 1)`) instead of the modulo operator for faster index wrapping.

## 📊 Performance

On an **Arch Linux** system using **GCC 15**, the queue achieves the following benchmarks:

| Metric | Result |
| :--- | :--- |
| **Throughput** | **~71.2 Million ops/sec** |
| **Average Latency** | **~14.04 nanoseconds** |
| **Elements Processed** | 1,000,000 (verified via checksum) |

## 🛠️ Build & Run

### Prerequisites
* CMake 3.15+
* C++20 compliant compiler (GCC 13+, Clang 15+)

### Commands
```bash
# Configure the project
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build the demo
cmake --build build --parallel

# Run the performance test
./build/atomic_queue_demo

```

## 📂 Project Structure

-   `include/atomic_queue/`: Core header-only implementation.
    
-   `src/`: Demonstration and integrity test code.
    
-   `benchmarks/`: (Coming Soon) Detailed micro-benchmarks using Google Benchmark.
    
-   `tests/`: (Coming Soon) Unit tests for edge cases and thread safety.
    

## 📜 License

This project is licensed under the MIT License.