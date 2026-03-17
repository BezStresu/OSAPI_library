#ifndef OSAPI_MUTEX_LINUX_H
#define OSAPI_MUTEX_LINUX_H

#include <pthread.h>

namespace osapi {

class Mutex : public MutexInterface
{
private:
    pthread_mutex_t mutex;

public:
    Mutex()
    {
        pthread_mutexattr_t attr;
        pthread_mutexattr_init(&attr);

        // Non-recursive, error-checking mutex
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_ERRORCHECK);
        pthread_mutex_init(&mutex, &attr);

        pthread_mutexattr_destroy(&attr);
    }

    virtual ~Mutex()
    {
        pthread_mutex_destroy(&mutex);
    }

    virtual bool lock(unsigned int /*timeout*/)
    {
        // Immediate failure on recursive lock by same thread
        return pthread_mutex_lock(&mutex) == 0;
    }

    virtual void unlock()
    {
        pthread_mutex_unlock(&mutex);
    }
};

} // namespace osapi

#endif // OSAPI_MUTEX_LINUX_H
