#include <iostream>
#include <cstdint>
#include <cmath>
#include <windows.h>
#include <chrono>

/**
 * Checks if the given number n is prime.
 * @param[in] n number to check
 * @retval true if the number is prime
 * @retval false if the number is NOT prime
 */
static bool isPrime(uint64_t n) {
    // TODO
    if (n < 2) return false;
    for(uint64_t i=2; i<=sqrt(n); ++i){
        if((n % i) == 0){
            return false;
        }
    }
    return true;
}

  struct Range {
    uint64_t lower; // lower number range boundary
    uint64_t upper; // upper number range boundary
    uint64_t increment; // how many numbers are we going to skip
 };

DWORD WINAPI primeTestThread(void* args) {
    // TODO
    Range* r = static_cast<Range*>(args);
    DWORD count = 0;
    for(uint64_t i = r->lower; i <= r->upper; i += r->increment){
        if(isPrime(i)){
            count++;
        }
    }

    return count;
 }

Range range, range2;

int main() {
    // setup range of numbers
    range.lower = 2; range.upper = 10000000; range.increment = 2;
    range2.lower = 3; range2.upper = 10000000; range2.increment = 2;
    // save start time
    auto startTime = std::chrono::system_clock::now();
    // create and run the thread
    HANDLE handle = CreateThread(nullptr, 0, primeTestThread, &range, 0 ,nullptr);
    HANDLE handle2 = CreateThread(nullptr, 0, primeTestThread, &range2, 0 ,nullptr);
    // wait for the thread to finish
    WaitForSingleObject(handle, INFINITE);
    WaitForSingleObject(handle2, INFINITE);
    // save end time
    auto endTime = std::chrono::system_clock::now();
    // get thread result
    DWORD result, result2;
    GetExitCodeThread(handle, &result);
    GetExitCodeThread(handle2, &result2);
    std::cout << "Found " << result << " prime numbers by worker 1." << std::endl;
    std::cout << "Found " << result2 << " prime numbers by worker 2." << std::endl;
    // print duration
    auto duration = endTime - startTime;
    std::cout << "Duration: " << std::chrono::duration <double, std::milli>(duration).count() << "ms." << std::endl;
    return 0;
}