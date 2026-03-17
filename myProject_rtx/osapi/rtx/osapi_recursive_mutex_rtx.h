#ifndef OSAPI_RECURSIVE_MUTEX_RTX_H
#define OSAPI_RECURSIVE_MUTEX_RTX_H

#include "osapi_mutex_interface.h"
#include "cmsis_os2.h"

namespace osapi {

class RecursiveMutex : public MutexInterface
{
private:
    osMutexId_t   mutex_;
    unsigned int  count_;

public:
    RecursiveMutex()
        : mutex_(nullptr),
          count_(0)
    {
        if (osKernelGetState() != osKernelInactive) {
            osMutexAttr_t attr{};
            attr.attr_bits = osMutexRecursive | osMutexPrioInherit;
            mutex_ = osMutexNew(&attr);
        }
    }

    virtual ~RecursiveMutex()
    {
        if (mutex_ != nullptr) {
            osMutexDelete(mutex_);
        }
    }

    virtual bool lock(unsigned int timeout)
    {
        // Kernel not running ? software recursive mutex
        if (osKernelGetState() != osKernelRunning) {
            count_++;
            return true;
        }

        // Kernel running ? CMSIS recursive mutex
        if (mutex_ == nullptr) {
            osMutexAttr_t attr{};
            attr.attr_bits = osMutexRecursive | osMutexPrioInherit;
            mutex_ = osMutexNew(&attr);
            if (mutex_ == nullptr)
                return false;
        }

        if (osMutexAcquire(mutex_, timeout) == osOK) {
            count_++;
            return true;
        }

        return false;
    }

    virtual void unlock()
    {
        if (count_ == 0)
            return;

        count_--;

        // Kernel not running ? nothing else to do
        if (osKernelGetState() != osKernelRunning)
            return;

        // Kernel running ? release CMSIS mutex only on last unlock
        if (mutex_ != nullptr && count_ == 0) {
            osMutexRelease(mutex_);
        }
    }
};

} // namespace osapi

#endif // OSAPI_RECURSIVE_MUTEX_RTX_H
