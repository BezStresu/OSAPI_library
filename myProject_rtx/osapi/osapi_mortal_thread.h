// 
// 
// TODO: replace this with your own implementation !!!
// 
// This is just a mock
//
//

/*
#ifndef OSAPI_MORTAL_THREAD_H
#define OSAPI_MORTAL_THREAD_H

#include "osapi.h"

namespace osapi {

class MortalThread
{
    public:
        MortalThread(int priority, unsigned int stackSize) { ; }
        virtual ~MortalThread() { ; }
        void kill() { ; }        
                bool run() { return false; }
                bool join(unsigned int timeout) { return false; }
                void sleep(unsigned int time) { ; }
    protected:
        virtual void begin() { ; }
        virtual void loop() = 0;
        virtual void end() { ; }
};

} // namespace osapi
 
#endif // OSAPI_MORTAL_THREAD_H

*/

#ifndef OSAPI_MORTAL_THREAD_H
#define OSAPI_MORTAL_THREAD_H

#include "osapi_thread_interface.h"
#include <atomic>
#include "osapi.h"

namespace osapi {

class MortalThread : private Thread
{
public:
    MortalThread(int priority, unsigned int stackSize)
        : Thread(priority, stackSize, JOINABLE),
          killed_(false)
    {
    }

    virtual ~MortalThread()
    {
        kill();
        join(100);
    }

    void kill()
    {
        killed_ = true;
    }

    bool run() override
    {
        return Thread::run();
    }

    bool join(unsigned int timeout) override
    {
        return Thread::join(timeout);
    }

    void sleep(unsigned int time) override
    {
        Thread::sleep(time);
    }

protected:
    virtual void begin() { }
    virtual void loop() = 0;
    virtual void end() { }

private:
    std::atomic<bool> killed_;

    virtual void job() override
    {
        begin();

        while (!killed_) {
            loop();
        }

        end();
    }
};

} // namespace osapi

#endif // OSAPI_MORTAL_THREAD_H
