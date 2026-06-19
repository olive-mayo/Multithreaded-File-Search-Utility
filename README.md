# Multithreaded File Search Utility

A high-performance command-line file search utility built in **C++** that performs concurrent keyword searches across files using **multithreading**, **mutex synchronization**, and **filesystem traversal**.

## Features

* Recursive directory traversal using C++17 filesystem APIs
* Concurrent file processing using `std::thread`
* Thread-safe output using `std::mutex` and `std::lock_guard`
* Atomic counters for statistics tracking
* Command-line interface
* Performance timing metrics
* Robust error handling for invalid paths and filesystem exceptions

## Technologies Used

* C++17
* STL
* Multithreading (`std::thread`)
* Synchronization (`std::mutex`, `std::lock_guard`)
* Atomic Operations (`std::atomic`)
* Filesystem Library (`std::filesystem`)
* File I/O (`ifstream`)
* Chrono Library (`std::chrono`)

---

## Compilation

Compile using a C++17-compatible compiler:

```bash
g++ -std=c++17 main.cpp -o search
```

---

## Usage

```bash
./search <directory_path> <keyword>
```

### Example

```bash
./search D:\Projects\letmeread class
```

### Sample Output

```text
D:\Projects\letmeread\backend\src\main\java\com\letmeread\backend\BackendApplication.java : Line 7 : public class BackendApplication {
D:\Projects\letmeread\backend\src\main\java\com\letmeread\backend\BackendApplication.java : Line 10 : SpringApplication.run(BackendApplication.class, args);
D:\Projects\letmeread\backend\src\main\java\com\letmeread\backend\auth\AuthController.java : Line 11 : public class AuthController {
D:\Projects\letmeread\backend\src\test\java\com\letmeread\backend\BackendApplicationTests.java : Line 7 : class BackendApplicationTests {
D:\Projects\letmeread\backend\.gitignore : Line 9 : .classpath
D:\Projects\letmeread\backend\mvnw : Line 205 : public class Downloader extends java.net.Authenticator

Files Scanned: 94
Matches Found: 6
Time Taken: 129 ms
```

---

## Error Handling

The application validates:

* Missing command-line arguments
* Invalid directory paths
* Non-directory paths
* Empty search keywords
* Filesystem traversal exceptions
* File access failures

---

## Concurrency Design

1. The filesystem is traversed recursively to discover files.
2. A worker thread is created for each file.
3. Each thread searches independently for the target keyword.
4. Shared console output is protected using a mutex.
5. Statistics are maintained using atomic counters.
6. The main thread waits for all worker threads using `join()`.

---

## Concepts Demonstrated

* Operating Systems Fundamentals
* Concurrency and Parallelism
* Thread Synchronization
* Race Condition Prevention
* Recursive Directory Traversal
* Command-Line Utility Design
* Performance Measurement
* Modern C++17 Development

---

## Future Improvements

* Thread Pool Implementation
* Configurable Worker Count
* Case-Insensitive Search
* File Extension Filters
* Result Export to CSV/TXT
* Regex-Based Searching
* Search Progress Indicator