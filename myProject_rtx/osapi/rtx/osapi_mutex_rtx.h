#ifndef OSAPI_MUTEX_RTX_H
#define OSAPI_MUTEX_RTX_H

#include "osapi_mutex_interface.h"
#include "cmsis_os2.h"

namespace osapi {

class Mutex : public MutexInterface
{
private:
    osMutexId_t mutex_;
    bool        softLocked_;

public:
    Mutex()
        : mutex_(nullptr),
          softLocked_(false)
    {
        if (osKernelGetState() != osKernelInactive) {
            mutex_ = osMutexNew(nullptr);
        }
    }

    virtual ~Mutex()
    {
        if (mutex_ != nullptr) {
            osMutexDelete(mutex_);
        }
    }

    virtual bool lock(unsigned int timeout)
    {
        // Kernel not running ? software mutex
        if (osKernelGetState() != osKernelRunning) {
            if (softLocked_) {
                return false;
            }
            softLocked_ = true;
            return true;
        }

        // Kernel running ? RTX mutex
        if (mutex_ == nullptr) {
            mutex_ = osMutexNew(nullptr);
            if (mutex_ == nullptr)
                return false;
        }

        return (osMutexAcquire(mutex_, timeout) == osOK);
    }

    virtual void unlock()
    {
        if (osKernelGetState() != osKernelRunning) {
            softLocked_ = false;
            return;
        }

        if (mutex_ != nullptr) {
            osMutexRelease(mutex_);
        }
    }
};

} // namespace osapi

#endif // OSAPI_MUTEX_RTX_H
