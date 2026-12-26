# Mutex

A mutex (short for mutual exclusion) is a synchronization primitive used to control access to a shared resource in a multithreaded environment. It ensures that only one thread can access the resource at a time, preventing race conditions and ensuring data consistency.

## Detailed Explanation of Mutex

### Concept of Mutex

- **Mutual Exclusion**: Ensures that multiple threads do not access a shared resource simultaneously.
- **Locking**: A thread locks a mutex before accessing the resource.
- **Unlocking**: Once done with the resource, the thread unlocks the mutex, allowing other threads to lock it.
- **Blocking**: If a thread tries to lock a mutex that is already locked, it will be blocked until the mutex becomes available.

### Usage Scenarios

- Protecting critical sections where shared data is accessed or modified.
- Coordinating access to shared resources like files, network connections, or memory.

### Mutex Operations

- **Lock**: Acquires the mutex. If the mutex is already locked by another thread, the calling thread will wait until the mutex becomes available.
- **Unlock**: Releases the mutex, allowing other threads to acquire it.
- **TryLock**: Attempts to acquire the mutex without blocking. Returns immediately with a success or failure indication.

## Source Code Example in C++ using 'std::mutex'

In C++, the Standard Library provides the std::mutex class for managing mutual exclusion.

```cpp
#include <iostream>
#include <thread>
#include <mutex>

std::mutex mtx;  // Mutex declaration
int shared_resource = 0;

void increment(int thread_id) {
    for (int i = 0; i < 100; ++i) {
        std::lock_guard<std::mutex> lock(mtx);  // Lock the mutex
        ++shared_resource;
        std::cout << "Thread " << thread_id << " incremented to " << shared_resource << std::endl;
        // Mutex is automatically unlocked when `lock` goes out of scope
    }
}

int main() {
    std::thread t1(increment, 1);
    std::thread t2(increment, 2);
    t1.join();
    t2.join();
    std::cout << "Final value of shared resource: " << shared_resource << std::endl;
    return 0;
}
```

### Explanation

- `std::mutex mtx;` declares a mutex.
- `std::lock_guard<std::mutex> lock(mtx);` locks the mutex. The mutex is unlocked when lock goes out of scope, ensuring that the mutex is always unlocked, even if an exception occurs.
- `increment` function increments a shared resource in a thread-safe manner.

## Example: Using std::unique_lock for More Control

```cpp
#include <iostream>
#include <thread>
#include <mutex>

std::mutex mtx;  // Mutex declaration
int shared_resource = 0;

void increment(int thread_id) {
    for (int i = 0; i < 100; ++i) {
        std::unique_lock<std::mutex> lock(mtx);  // Lock the mutex
        ++shared_resource;
        std::cout << "Thread " << thread_id << " incremented to " << shared_resource << std::endl;
        lock.unlock();  // Explicitly unlock the mutex before the end of the scope
        // Perform other operations without holding the mutex
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

int main() {
    std::thread t1(increment, 1);
    std::thread t2(increment, 2);
    t1.join();
    t2.join();
    std::cout << "Final value of shared resource: " << shared_resource << std::endl;
    return 0;
}
```

### Explanation

- `std::unique_lock<std::mutex> lock(mtx);` provides more control over the locking mechanism.
- `lock.unlock();` explicitly unlocks the mutex before the end of the scope, allowing the thread to perform other operations without holding the mutex.

## Example: Using std::try_lock to Avoid Blocking

```cpp
#include <iostream>
#include <thread>
#include <mutex>

std::mutex mtx;  // Mutex declaration
int shared_resource = 0;

void try_increment(int thread_id) {
    for (int i = 0; i < 100; ++i) {
        if (mtx.try_lock()) {  // Try to lock the mutex
            ++shared_resource;
            std::cout << "Thread " << thread_id << " incremented to " << shared_resource << std::endl;
            mtx.unlock();  // Explicitly unlock the mutex
        } else {
            std::cout << "Thread " << thread_id << " could not lock the mutex" << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

int main() {
    std::thread t1(try_increment, 1);
    std::thread t2(try_increment, 2);
    t1.join();
    t2.join();
    std::cout << "Final value of shared resource: " << shared_resource << std::endl;
    return 0;
}
```

### Explanation

- `mtx.try_lock()` attempts to lock the mutex without blocking. If the mutex is already locked, it returns false immediately.
- The thread only increments the shared resource if it successfully locks the mutex.

## Key Points to Remember

- **Deadlock**: A situation where two or more threads are waiting for each other to release a resource, causing them to be stuck indefinitely. Avoiding deadlock requires careful design, such as always acquiring locks in the same order.
- **Performance**: Excessive locking can lead to performance bottlenecks, especially in highly concurrent systems. Minimizing the scope of the lock and using more sophisticated synchronization mechanisms (like read-write locks) can help.

## Conclusion

Mutexes are a fundamental tool for managing concurrent access to shared resources. By locking and unlocking mutexes appropriately, we can ensure that our programs operate correctly and efficiently in a multithreaded environment. Proper use of mutexes involves understanding potential issues like deadlock and performance bottlenecks and designing your code to minimize these problems.

---

# Semaphores

A semaphore is a synchronization primitive used to control access to a shared resource by multiple threads. It is a more generalized synchronization tool compared to mutexes and can be used to solve a variety of concurrency problems. Semaphores can be used to signal the availability of a resource and manage a fixed number of resources.

## Detailed Explanation of Semaphores

### Concept of Semaphores

#### Counting Semaphores

- These maintain a count of available resources.
- The count is decremented when a thread acquires the semaphore and incremented when a thread releases it.
- Counting semaphores are used when you have a fixed number of identical resources.

#### Example 1: Counting Semaphore using POSIX Semaphores

In Unix-like systems, we can use POSIX semaphores provided by the <semaphore.h> library.

```cpp
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <unistd.h>

sem_t semaphore;  // Semaphore declaration

void worker(int id) {
    sem_wait(&semaphore);  // P (Wait) operation
    std::cout << "Thread " << id << " is working\n";
    sleep(1);  // Simulate work
    std::cout << "Thread " << id << " is done\n";
    sem_post(&semaphore);  // V (Signal) operation
}

int main() {
    sem_init(&semaphore, 0, 2);  // Initialize semaphore with a count of 2
    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    std::thread t3(worker, 3);
    std::thread t4(worker, 4);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    sem_destroy(&semaphore);  // Destroy semaphore
    return 0;
}
```

#### Explanation

- `sem_init(&semaphore, 0, 2);` initializes the semaphore with a count of 2, allowing up to two threads to enter the critical section simultaneously.
- `sem_wait(&semaphore);` decrements the semaphore, blocking if the count is zero.
- `sem_post(&semaphore);` increments the semaphore, potentially unblocking a waiting thread.

#### Binary Semaphores

- These act as a lock, like a mutex, with a count of either 0 or 1.
- A binary semaphore is used to signal between threads, ensuring mutual exclusion.
- It is effectively the same as a mutex but can be more general.

#### Example 2: Binary Semaphore using C++ Standard Library (Simulated)

C++ does not have built-in semaphore support in the standard library, but we can simulate a binary semaphore using std::condition_variable and std::mutex.

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

class BinarySemaphore {
public:
    BinarySemaphore() : flag(false) {}
    
    void wait() {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]() { return flag; });
        flag = false;
    }
    
    void signal() {
        std::unique_lock<std::mutex> lock(mtx);
        flag = true;
        cv.notify_one();
    }
    
private:
    std::mutex mtx;
    std::condition_variable cv;
    bool flag;
};

BinarySemaphore semaphore;

void worker(int id) {
    semaphore.wait();  // Wait operation
    std::cout << "Thread " << id << " is working\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));  // Simulate work
    std::cout << "Thread " << id << " is done\n";
    semaphore.signal();  // Signal operation
}

int main() {
    semaphore.signal();  // Initialize the binary semaphore
    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    t1.join();
    t2.join();
    return 0;
}
```

#### Explanation

- `BinarySemaphore` class encapsulates the semaphore functionality using std::mutex and std::condition_variable.
- `wait()`: Blocks until the semaphore is signaled.
- `signal()`: Signals the semaphore, allowing one waiting thread to proceed.
- The worker function waits for the semaphore, performs some work, and then signals the semaphore.

### P (Wait) and V (Signal) Operations

- **P (Wait) Operation**: Decrements the semaphore count. If the count is zero, the thread blocks until the count becomes positive.
- **V (Signal) Operation**: Increments the semaphore count. If there are blocked threads, one of them is unblocked.

### Usage Scenarios

- Controlling access to a pool of resources (e.g., thread pools, connection pools).
- Signaling between threads (e.g., producer-consumer problems).

### Semaphore Operations

- **Wait (P operation)**: Waits for the semaphore to become positive, then decrements it.
- **Signal (V operation)**: Increments the semaphore, potentially unblocking a waiting thread.

## Source Code Example in C++ using Semaphores

C++ does not have a semaphore class in the standard library, but we can use the POSIX semaphore library available on Unix-like systems. Alternatively, we can implement a simple semaphore using std::condition_variable and std::mutex.

```cpp
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <unistd.h>

sem_t semaphore;  // Semaphore declaration

void worker(int id) {
    sem_wait(&semaphore);  // P (Wait) operation
    std::cout << "Thread " << id << " is working\n";
    sleep(1);  // Simulate work
    std::cout << "Thread " << id << " is done\n";
    sem_post(&semaphore);  // V (Signal) operation
}

int main() {
    sem_init(&semaphore, 0, 2);  // Initialize semaphore with a count of 2
    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    std::thread t3(worker, 3);
    std::thread t4(worker, 4);
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    sem_destroy(&semaphore);  // Destroy semaphore
    return 0;
}
```

### Explanation

- `sem_init(&semaphore, 0, 2);` initializes the semaphore with a count of 2, meaning up to two threads can enter the critical section simultaneously.
- `sem_wait(&semaphore);` performs the P (Wait) operation, decrementing the semaphore and potentially blocking if the count is zero.
- `sem_post(&semaphore);` performs the V (Signal) operation, incrementing the semaphore and potentially unblocking a waiting thread.

## Example: Implementing a Simple Semaphore in C++ using std::condition_variable

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>

class Semaphore {
public:
    Semaphore(int count_ = 0) : count(count_) {}
    
    void notify() {
        std::unique_lock<std::mutex> lock(mtx);
        ++count;
        cv.notify_one();
    }
    
    void wait() {
        std::unique_lock<std::mutex> lock(mtx);
        while(count == 0) {
            cv.wait(lock);
        }
        --count;
    }
    
private:
    std::mutex mtx;
    std::condition_variable cv;
    int count;
};

Semaphore semaphore(2);  // Semaphore with count 2

void worker(int id) {
    semaphore.wait();
    std::cout << "Thread " << id << " is working\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));  // Simulate work
    std::cout << "Thread " << id << " is done\n";
    semaphore.notify();
}

int main() {
    std::vector<std::thread> threads;
    for (int i = 1; i <= 4; ++i) {
        threads.push_back(std::thread(worker, i));
    }
    for (auto& t : threads) {
        t.join();
    }
    return 0;
}
```

### Explanation

- `Semaphore` class: Encapsulates a semaphore using std::mutex and std::condition_variable.
- `notify()`: Increments the semaphore count and notifies one waiting thread.
- `wait()`: Decrements the semaphore count. If the count is zero, the thread waits.
- Worker function: Each thread calls wait() before entering the critical section and notify() after leaving it, ensuring that only two threads can work simultaneously.

## Key Points to Remember

- **Deadlock**: Like mutexes, improper use of semaphores can lead to deadlocks. Avoiding deadlock requires careful design and understanding of semaphore usage.
- **Performance**: Semaphores are more flexible than mutexes and can be used to solve a broader range of synchronization problems. However, excessive use of semaphores can lead to performance issues.

## Types of Semaphores

### Named Semaphores

Named semaphores are semaphores that are identified by a name, allowing them to be shared across multiple processes. Unlike unnamed semaphores, which are typically used for synchronization within a single process, named semaphores can be used for inter-process synchronization.

#### Concept of Named Semaphores

- Named semaphores have a name, which allows them to be accessed by different processes.
- They are created using sem_open() and can be opened by multiple processes.
- Named semaphores are useful for synchronizing access to shared resources across different processes.
- Named semaphores exist in the system until they are explicitly removed using sem_unlink().

#### Operations on Named Semaphores

- `sem_open()`: Creates or opens a named semaphore.
- `sem_wait()`: Decrements the semaphore value. If the value is zero, it blocks until the semaphore becomes positive.
- `sem_post()`: Increments the semaphore value, potentially unblocking a waiting thread.
- `sem_close()`: Closes the semaphore descriptor.
- `sem_unlink()`: Removes the named semaphore from the system.

#### Producer-Consumer Example using Named Semaphores

```cpp
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <fcntl.h>  // For O_* constants
#include <unistd.h>
#include <sys/mman.h>
#include <cstring>

const char* semName = "/my_named_semaphore";
const int BUFFER_SIZE = 10;

struct SharedMemory {
    int buffer[BUFFER_SIZE];
    int index;
};

void producer(SharedMemory* shared, sem_t* sem) {
    for (int i = 0; i < 20; ++i) {
        sem_wait(sem);
        shared->buffer[shared->index] = i;
        std::cout << "Produced: " << i << std::endl;
        shared->index = (shared->index + 1) % BUFFER_SIZE;
        sem_post(sem);
        sleep(1);
    }
}

void consumer(SharedMemory* shared, sem_t* sem) {
    for (int i = 0; i < 20; ++i) {
        sem_wait(sem);
        int item = shared->buffer[(shared->index - 1 + BUFFER_SIZE) % BUFFER_SIZE];
        std::cout << "Consumed: " << item << std::endl;
        sem_post(sem);
        sleep(1);
    }
}

int main() {
    int shm_fd = shm_open("/my_shared_memory", O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd, sizeof(SharedMemory));
    SharedMemory* shared = (SharedMemory*)mmap(0, sizeof(SharedMemory), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    shared->index = 0;
    sem_t* sem = sem_open(semName, O_CREAT, 0666, 1);
    
    std::thread prodThread(producer, shared, sem);
    std::thread consThread(consumer, shared, sem);
    
    prodThread.join();
    consThread.join();
    
    munmap(shared, sizeof(SharedMemory));
    close(shm_fd);
    shm_unlink("/my_shared_memory");
    sem_close(sem);
    sem_unlink(semName);
    return 0;
}
```

#### Explanation

- **Shared Memory**:
  - Shared memory is created using shm_open() and mmap() to allow inter-process communication.
  - SharedMemory structure holds a buffer and an index for the producer-consumer problem.

- **Semaphore Operations**:
  - `sem_open(semName, O_CREAT, 0666, 1)` creates or opens a named semaphore with an initial value of 1.
  - `sem_wait(sem)` and `sem_post(sem)` are used for decrementing and incrementing the semaphore, ensuring mutual exclusion.

- **Producer and Consumer Threads**:
  - The producer thread adds items to the buffer and updates the index.
  - The consumer thread reads items from the buffer.

- **Cleanup**:
  - Shared memory is unmapped and unlinked using munmap(), close(), and shm_unlink().
  - Semaphore is closed and unlinked using sem_close() and sem_unlink().

#### Key Points to Remember

- **Synchronization**: Named semaphores provide a way to synchronize access to shared resources across different processes.
- **Resource Management**: Proper creation, usage, and cleanup of named semaphores and shared memory are crucial to avoid resource leaks.
- **Inter-Process Communication**: Named semaphores combined with shared memory offer a powerful mechanism for inter-process communication.

### Unnamed Semaphores

Unnamed semaphores are semaphores that do not have a name and are typically used for synchronization within a single process or between threads in the same process. They are created using the sem_init function and do not require a name to be shared. Unnamed semaphores are useful for thread synchronization in shared memory.

#### Concept of Unnamed Semaphores

- **Initialization**: Unnamed semaphores are initialized using sem_init.
- **Usage**: They are used for synchronization within a process, typically among threads.
- **Scope**: The semaphore is not visible outside the process and is limited to the address space of the process.

#### Operations on Unnamed Semaphores

- `sem_init()`: Initializes the unnamed semaphore.
- `sem_wait()`: Decrements the semaphore value. If the value is zero, it blocks until the semaphore becomes positive.
- `sem_post()`: Increments the semaphore value, potentially unblocking a waiting thread.
- `sem_destroy()`: Destroys the semaphore.

#### Producer-Consumer Example using Unnamed Semaphores

```cpp
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <unistd.h>

const int BUFFER_SIZE = 10;

struct SharedBuffer {
    int buffer[BUFFER_SIZE];
    int index;
    sem_t empty;
    sem_t full;
    sem_t mutex;
};

void producer(SharedBuffer* shared) {
    for (int i = 0; i < 20; ++i) {
        sem_wait(&shared->empty);  // Wait for an empty slot
        sem_wait(&shared->mutex);  // Lock the buffer
        shared->buffer[shared->index] = i;
        std::cout << "Produced: " << i << std::endl;
        shared->index = (shared->index + 1) % BUFFER_SIZE;
        sem_post(&shared->mutex);  // Unlock the buffer
        sem_post(&shared->full);   // Signal a full slot
        sleep(1);  // Simulate production time
    }
}

void consumer(SharedBuffer* shared) {
    for (int i = 0; i < 20; ++i) {
        sem_wait(&shared->full);   // Wait for a full slot
        sem_wait(&shared->mutex);  // Lock the buffer
        int item = shared->buffer[(shared->index - 1 + BUFFER_SIZE) % BUFFER_SIZE];
        std::cout << "Consumed: " << item << std::endl;
        sem_post(&shared->mutex);  // Unlock the buffer
        sem_post(&shared->empty);  // Signal an empty slot
        sleep(1);  // Simulate consumption time
    }
}

int main() {
    SharedBuffer shared;
    shared.index = 0;
    
    // Initialize semaphores
    sem_init(&shared.empty, 0, BUFFER_SIZE);  // Initially, all slots are empty
    sem_init(&shared.full, 0, 0);             // Initially, no slots are full
    sem_init(&shared.mutex, 0, 1);            // Binary semaphore for mutual exclusion
    
    std::thread prodThread(producer, &shared);
    std::thread consThread(consumer, &shared);
    
    prodThread.join();
    consThread.join();
    
    // Destroy semaphores
    sem_destroy(&shared.empty);
    sem_destroy(&shared.full);
    sem_destroy(&shared.mutex);
    return 0;
}
```

#### Explanation

- **SharedBuffer Structure**:
  - `buffer`: An array to hold the produced items.
  - `index`: Index to track the position in the buffer.
  - `empty`: Semaphore to track empty slots in the buffer.
  - `full`: Semaphore to track full slots in the buffer.
  - `mutex`: Semaphore for mutual exclusion to protect the buffer.

- **Producer Function**:
  - Waits for an empty slot using `sem_wait(&shared->empty)`.
  - Locks the buffer using `sem_wait(&shared->mutex)`.
  - Produces an item and updates the buffer.
  - Unlocks the buffer using `sem_post(&shared->mutex)`.
  - Signals that a slot is full using `sem_post(&shared->full)`.

- **Consumer Function**:
  - Waits for a full slot using `sem_wait(&shared->full)`.
  - Locks the buffer using `sem_wait(&shared->mutex)`.
  - Consumes an item from the buffer.
  - Unlocks the buffer using `sem_post(&shared->mutex)`.
  - Signals that a slot is empty using `sem_post(&shared->empty)`.

- **Initialization and Cleanup**:
  - Semaphores are initialized using sem_init.
  - Semaphores are destroyed using sem_destroy after the threads are done.

#### Key Points to Remember

- **Thread Synchronization**: Unnamed semaphores are used for synchronizing threads within the same process.
- **Initialization**: Proper initialization of semaphores is crucial for correct operation.
- **Resource Management**: Proper destruction of semaphores is important to release resources.

## Conclusion

Semaphores are a powerful synchronization tool for managing access to shared resources in a multithreaded environment. They provide a way to control the number of threads that can access a resource simultaneously, making them suitable for a wide range of concurrency problems. Proper understanding and use of semaphore operations (wait and signal) are crucial for ensuring correct and efficient program behaviour.

---

# Deadlocks

Deadlocks are a critical issue in concurrent programming, where two or more threads are unable to proceed because each is waiting for the other to release a resource. Deadlocks can cause programs to hang indefinitely, and they are challenging to debug and resolve. Understanding the conditions that lead to deadlocks and implementing strategies to avoid them are essential skills for concurrent programming.

## Four Conditions for Deadlock

Four conditions must hold simultaneously for a deadlock to occur:

- **Mutual Exclusion**: At least one resource must be held in a non-shareable mode.
- **Hold and Wait**: A process holding at least one resource is waiting to acquire additional resources held by other processes.
- **No Preemption**: Resources cannot be forcibly removed from the processes holding them until the resource is voluntarily released.
- **Circular Wait**: There exists a set of processes {P1, P2, ..., Pn} such that P1 is waiting for a resource held by P2, P2 is waiting for a resource held by P3, ..., and Pn is waiting for a resource held by P1.

## Deadlock Example: Dining Philosophers Problem

In this example, we simulate a classic deadlock scenario known as the Dining Philosophers problem, simplified to involve two philosophers.

```cpp
#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

std::mutex fork1;
std::mutex fork2;

void philosopherA() {
    std::cout << "Philosopher A is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Philosopher A is hungry and tries to pick up fork 1.\n";
    fork1.lock();
    std::cout << "Philosopher A picked up fork 1.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Philosopher A tries to pick up fork 2.\n";
    fork2.lock();
    std::cout << "Philosopher A picked up fork 2.\n";
    std::cout << "Philosopher A is eating.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    fork2.unlock();
    fork1.unlock();
    std::cout << "Philosopher A finished eating and put down the forks.\n";
}

void philosopherB() {
    std::cout << "Philosopher B is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    std::cout << "Philosopher B is hungry and tries to pick up fork 2.\n";
    fork2.lock();
    std::cout << "Philosopher B picked up fork 2.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Philosopher B tries to pick up fork 1.\n";
    fork1.lock();
    std::cout << "Philosopher B picked up fork 1.\n";
    std::cout << "Philosopher B is eating.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    fork1.unlock();
    fork2.unlock();
    std::cout << "Philosopher B finished eating and put down the forks.\n";
}

int main() {
    std::thread t1(philosopherA);
    std::thread t2(philosopherB);
    t1.join();
    t2.join();
    return 0;
}
```

### Explanation

- **Philosopher A**: Tries to pick up fork1 first and then fork2.
- **Philosopher B**: Tries to pick up fork2 first and then fork1.
- **Deadlock Scenario**: If Philosopher A picks up fork1 and Philosopher B picks up fork2 simultaneously, both will wait indefinitely for the other fork to be released.

## Avoiding Deadlocks

There are several strategies to avoid deadlocks:

### Strategy 1: Avoid Circular Wait

Impose a strict order in which locks must be acquired. For example, always acquire fork1 before fork2 for both philosophers.

```cpp
void philosopherA() {
    std::cout << "Philosopher A is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "Philosopher A is hungry and tries to pick up fork 1.\n";
    fork1.lock();
    std::cout << "Philosopher A picked up fork 1.\n";
    std::cout << "Philosopher A tries to pick up fork 2.\n";
    fork2.lock();
    std::cout << "Philosopher A picked up fork 2.\n";
    std::cout << "Philosopher A is eating.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    fork2.unlock();
    fork1.unlock();
    std::cout << "Philosopher A finished eating and put down the forks.\n";
}

void philosopherB() {
    std::cout << "Philosopher B is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    std::cout << "Philosopher B is hungry and tries to pick up fork 1.\n";
    fork1.lock();
    std::cout << "Philosopher B picked up fork 1.\n";
    std::cout << "Philosopher B tries to pick up fork 2.\n";
    fork2.lock();
    std::cout << "Philosopher B picked up fork 2.\n";
    std::cout << "Philosopher B is eating.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    fork2.unlock();
    fork1.unlock();
    std::cout << "Philosopher B finished eating and put down the forks.\n";
}
```

### Strategy 2: Try-lock Mechanism

Use std::try_lock to attempt to acquire both locks without blocking.

```cpp
void philosopherA() {
    std::cout << "Philosopher A is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    while (true) {
        if (std::try_lock(fork1, fork2) == -1) {
            std::cout << "Philosopher A picked up both forks.\n";
            std::cout << "Philosopher A is eating.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            fork2.unlock();
            fork1.unlock();
            std::cout << "Philosopher A finished eating and put down the forks.\n";
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void philosopherB() {
    std::cout << "Philosopher B is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    while (true) {
        if (std::try_lock(fork1, fork2) == -1) {
            std::cout << "Philosopher B picked up both forks.\n";
            std::cout << "Philosopher B is eating.\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            fork2.unlock();
            fork1.unlock();
            std::cout << "Philosopher B finished eating and put down the forks.\n";
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
```

### Strategy 3: Use a Higher-Level Locking Mechanism

Use std::scoped_lock to acquire multiple locks at once without deadlock.

```cpp
void philosopherA() {
    std::cout << "Philosopher A is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    {
        std::scoped_lock lock(fork1, fork2);
        std::cout << "Philosopher A picked up both forks.\n";
        std::cout << "Philosopher A is eating.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "Philosopher A finished eating and put down the forks.\n";
    }
}

void philosopherB() {
    std::cout << "Philosopher B is thinking.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    {
        std::scoped_lock lock(fork1, fork2);
        std::cout << "Philosopher B picked up both forks.\n";
        std::cout << "Philosopher B is eating.\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "Philosopher B finished eating and put down the forks.\n";
    }
}
```

## Conclusion

Deadlocks are a significant problem in concurrent programming that can cause a program to hang indefinitely. Understanding the conditions that lead to deadlocks and implementing strategies to avoid them are crucial for developing robust concurrent applications.
