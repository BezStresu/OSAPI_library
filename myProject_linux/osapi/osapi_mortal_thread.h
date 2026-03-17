#ifndef OSAPI_MORTAL_THREAD_H
#define OSAPI_MORTAL_THREAD_H

namespace osapi {

class MortalThread : public Thread
{
private:
    volatile bool killSignal;

public:
    MortalThread(int priority, unsigned int stackSize)
        : Thread(priority, stackSize, JOINABLE),
          killSignal(false)
    {}

    virtual ~MortalThread() {}

    void kill()
    {
        killSignal = true;
    }

protected:
    virtual void job() override
    {
        begin();

        while (!killSignal) {
            loop();
        }

        end();
    }

    virtual void begin() { }
    virtual void loop() = 0;
    virtual void end() { }
};

} // namespace osapi

#endif // OSAPI_MORTAL_THREAD_H
