#ifndef OSAPI_RECURSIVE_MUTEX_LINUX_H
#define OSAPI_RECURSIVE_MUTEX_LINUX_H

#include <pthread.h>

namespace osapi {

class RecursiveMutex : public MutexInterface
{
private:
    pthread_mutex_t mutex;

public:
    RecursiveMutex()
    {
        pthread_mutexattr_t attr;
        pthread_mutexattr_init(&attr);

        // Recursive mutex
        pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&mutex, &attr);

        pthread_mutexattr_destroy(&attr);
    }

    virtual ~RecursiveMutex()
    {
        pthread_mutex_destroy(&mutex);
    }

    virtual bool lock(unsigned int /*timeout*/)
    {
        return pthread_mutex_lock(&mutex) == 0;
    }

    virtual void unlock()
    {
        pthread_mutex_unlock(&mutex);
    }
};

} // namespace osapi

#endif // OSAPI_RECURSIVE_MUTEX_LINUX_H
