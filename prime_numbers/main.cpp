#include <iostream>
#include <cstdint>
#include <cmath>
#include <windows.h>
#include <map>
#include <chrono>
using namespace std::chrono_literals;

/// The range of numbers to search
const uint64_t numberLimit = 10*1000*1000;

/// Definition of a range of numbers
struct Range {
    uint64_t lower; // lower number range boundary
    uint64_t upper; // upper number range boundary
};

/**
 * Checks if the given number n is prime.
 * @param[in] n number to check
 * @retval true if the number is prime
 * @retval false if the number is NOT prime
*/
bool isPrime(uint64_t n) {
    if (n == 1) return false;

    for (uint64_t div = 2; div <= sqrt(n); div++) {
        if (n % div == 0) {
            return false;
        }
    }

    return true;
}

HANDLE mutex;

Range GetNextRange(){ 
    Range range;
    static uint64_t top = 0;

    WaitForSingleObject(mutex, INFINITE);

    range.lower = top+1;
    top += 1000;
    if( top > numberLimit){
        top = numberLimit;
    }
    range.upper = top;

    ReleaseMutex(mutex);
    
    return range;
}

/**
 * Definition of a worker thread
 */
DWORD WINAPI primeTestThread(void* args) {
    DWORD count = 0;    // number of primes found by this thread

    Range range;
    do{
        range = GetNextRange();
        for(uint64_t n = range.lower; n <= range.upper; n++){
            if(isPrime(n) == true){
                count++;
            }

        }
    } while (range.upper < numberLimit);

    return count;
}

#define THREAD_COUNT 32


int main() {

    mutex = CreateMutex(nullptr, false, nullptr);

    // save start time
    auto startTime = std::chrono::system_clock::now();

    std::array<HANDLE, THREAD_COUNT> threads;

    for(auto& t : threads){
        t = CreateThread(nullptr, 0, primeTestThread, nullptr, 0 ,nullptr);
    }

    WaitForMultipleObjects(THREAD_COUNT, threads.data(), true, INFINITE);

    // save end time
    auto endTime = std::chrono::system_clock::now();

    // Get results
    uint64_t total = 0;
    for(auto t : threads) {
        DWORD result;
        GetExitCodeThread(t, &result);
        total += result;
    }

    // print total

    std::cout << "Total: " << total << std::endl;
    
    // print duration
    auto duration = endTime - startTime;
    std::cout << "Duration: " << std::chrono::duration <double, std::milli>(duration).count() << "ms." << std::endl;
    return 0;
}