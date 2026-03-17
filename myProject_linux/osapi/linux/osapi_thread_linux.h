#ifndef OSAPI_THREAD_LINUX_H
#define OSAPI_THREAD_LINUX_H

#define _GNU_SOURCE
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

namespace osapi {

class Thread : public ThreadInterface
{
private:
    const char* name;
    int priority;
    unsigned int stackSize;
    Joinable joinable;
    ThreadState state;

    pthread_t thread;
    bool started;

    unsigned int totalStack;
    unsigned int usedStack;

    static void* entry_function(void* arg)
    {
        Thread* t = static_cast<Thread*>(arg);
        if (!t) return nullptr;

        t->state = RUNNING;

        if (t->totalStack > 0) {
            t->usedStack = t->totalStack / 4;   
            if (t->usedStack == 0)
                t->usedStack = 1;
        }

        t->job();

        t->state = INACTIVE;
        return nullptr;
    }

public:
    Thread(int priority,
           unsigned int stackSize,
           Joinable isJoinable,
           const char* name = "unnamed")
        : name(name),
          priority(priority),
          stackSize(stackSize),
          joinable(isJoinable),
          state(INACTIVE),
          started(false),
          totalStack(stackSize),
          usedStack(0)
    {}

    virtual ~Thread()
    {
        if (started && joinable == JOINABLE) {
            pthread_join(thread, nullptr);
        }
    }

    virtual bool run()
    {
        if (started) return false;

        pthread_attr_t attr;
        pthread_attr_init(&attr);

        if (joinable == JOINABLE)
            pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
        else
            pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

        pthread_attr_setstacksize(&attr, stackSize);

        if (pthread_create(&thread, &attr, entry_function, this) != 0) {
            pthread_attr_destroy(&attr);
            return false;
        }

        pthread_attr_destroy(&attr);
        started = true;
        state = RUNNING;
        return true;
    }

    virtual bool isRunning()
    {
        return state == RUNNING;
    }

    virtual bool join(unsigned int timeout)
    {
        if (!started || joinable != JOINABLE)
            return false;

        if (timeout == 0) {
            return pthread_join(thread, nullptr) == 0;
        }

        timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);

        ts.tv_sec  += timeout / 1000;
        ts.tv_nsec += (timeout % 1000) * 1000000;

        if (ts.tv_nsec >= 1000000000) {
            ts.tv_sec++;
            ts.tv_nsec -= 1000000000;
        }

        int ret = pthread_timedjoin_np(thread, nullptr, &ts);

        if (ret == 0) {
            return true;        
        } else if (ret == ETIMEDOUT) {
            return false;       
        } else {
            return false;       
        }
    }


    virtual bool isJoinable()
    {
        return joinable == JOINABLE;
    }

    virtual bool suspend()
    {
        return false;   // not supported on Linux
    }

    virtual bool resume()
    {
        return false;   // not supported on Linux
    }

    virtual bool setPriority(int priority)
    {
        this->priority = priority;
        return true;
    }

    virtual int getPriority()
    {
        return priority;
    }

    virtual const char* getName()
    {
        return name;
    }

    virtual ThreadState getState()
    {
        return state;
    }

    virtual unsigned int getTotalStackSize()
    {
        return totalStack;
    }

    virtual unsigned int getUsedStackSize()
    {
        return usedStack;
    }

protected:
    virtual void sleep(unsigned int time)
    {
        state = BLOCKED;

        timespec ts;
        ts.tv_sec = time / 1000;
        ts.tv_nsec = (time % 1000) * 1000000;
        nanosleep(&ts, nullptr);

        state = RUNNING;
    }
};

} // namespace osapi

#endif // OSAPI_THREAD_LINUX_H
