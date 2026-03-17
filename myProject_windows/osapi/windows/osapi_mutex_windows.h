#ifndef OSAPI_MUTEX_WINDOWS_H
#define OSAPI_MUTEX_WINDOWS_H

#include <windows.h>

namespace osapi {

class Mutex : public MutexInterface {
private:
    HANDLE semH;

public:
    Mutex() {
        semH = CreateSemaphore(nullptr, 1, 1, nullptr);
    }

    virtual ~Mutex() {
        if (semH)
            CloseHandle(semH);
    }

    virtual bool lock(unsigned int timeout) {
        if (!semH) return false;

        DWORD ret = WaitForSingleObject(semH, timeout);

        if (ret == WAIT_OBJECT_0) {
            return true;
        }
        return false;
    }

    virtual void unlock() {
        if (!semH) return;
        ReleaseSemaphore(semH, 1, nullptr);
    }
};

} // namespace osapi

#endif // OSAPI_MUTEX_WINDOWS_H
