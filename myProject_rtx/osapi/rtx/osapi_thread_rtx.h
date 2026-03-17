#ifndef OSAPI_THREAD_RTX_H
#define OSAPI_THREAD_RTX_H

#include "osapi_thread_interface.h"
#include "cmsis_os2.h"

namespace osapi {

class Thread : public ThreadInterface {
		private:
    osThreadId_t       threadId_;
    osEventFlagsId_t   joinEvent_;
    bool               suspended_;
    int                priority_;
    unsigned int       stackSize_;
    Joinable           joinable_;
    const char*        name_;
    volatile bool      running_;

    static void threadTrampoline(void* argument) {
				Thread* self = static_cast<Thread*>(argument);
				if (!self) {
						osThreadExit();
				}

				self->running_   = true;
				self->suspended_ = false;

				self->job();

				self->running_   = false;
				self->suspended_ = false;
				self->threadId_  = nullptr;

				if (self->joinable_ == JOINABLE && self->joinEvent_) {
						osEventFlagsSet(self->joinEvent_, 0x1);
				}

				osThreadExit();
		}


		public:
    Thread(int priority,
           unsigned int stackSize,
           Joinable isJoinable,
           const char* name = "unnamed")
        : threadId_(nullptr),
          joinEvent_(nullptr),
          suspended_(false),
          priority_(priority),
          stackSize_(stackSize),
          joinable_(isJoinable),
          name_(name),
          running_(false)
    {
        if (joinable_ == JOINABLE) {
            joinEvent_ = osEventFlagsNew(nullptr);
        }
    }

    virtual ~Thread()
    {
        if (threadId_ != nullptr) {
            osThreadTerminate(threadId_);
        }

        if (joinEvent_ != nullptr) {
            osEventFlagsDelete(joinEvent_);
        }
    }

    virtual bool run()
    {
        if (threadId_ != nullptr)
            return false;

        suspended_ = false;
        running_   = true;

        osThreadAttr_t attr{};
        attr.name       = name_;
        attr.priority   = static_cast<osPriority_t>(priority_);
        attr.stack_size = stackSize_;

        threadId_ = osThreadNew(threadTrampoline, this, &attr);
        if (threadId_ == nullptr) {
            running_ = false;
            return false;
        }

        return true;
    }

    virtual bool isRunning()
    {
        if (threadId_ == nullptr)
            return false;

        if (suspended_)
            return false;

        osThreadState_t st = osThreadGetState(threadId_);
        return (st == osThreadRunning ||
                st == osThreadReady   ||
                st == osThreadBlocked);
    }

    virtual bool join(unsigned int timeout)
    {
        if (joinable_ != JOINABLE || joinEvent_ == nullptr)
            return false;

        uint32_t flags = osEventFlagsWait(
            joinEvent_,
            0x1,
            osFlagsWaitAny,
            timeout
        );

        return (flags & 0x1);
    }

    virtual bool isJoinable()
    {
        return (joinable_ == JOINABLE);
    }

    virtual bool suspend()
    {
        if (threadId_ == nullptr)
            return false;

        suspended_ = true;
        return (osThreadSuspend(threadId_) == osOK);
    }

    virtual bool resume()
    {
        if (threadId_ == nullptr)
            return false;

        suspended_ = false;
        return (osThreadResume(threadId_) == osOK);
    }

    virtual bool setPriority(int priority)
    {
        if (threadId_ == nullptr)
            return false;

        priority_ = priority;
        return (osThreadSetPriority(threadId_,
                static_cast<osPriority_t>(priority)) == osOK);
    }

    virtual int getPriority()
    {
        if (threadId_ == nullptr)
            return priority_;

        return static_cast<int>(osThreadGetPriority(threadId_));
    }

    virtual const char* getName()
    {
        return name_;
    }

		virtual ThreadState getState()
		{
				if (threadId_ == nullptr)
						return INACTIVE;

				if (suspended_)
						return SUSPENDED;

				if (osThreadGetId() == threadId_)
						return RUNNING;

				switch (osThreadGetState(threadId_)) {
						case osThreadReady:
								return READY;

						case osThreadRunning:
								return READY;

						case osThreadBlocked:
								return BLOCKED;

						case osThreadInactive:
						case osThreadTerminated:
								return INACTIVE;

						default:
								return UNKNOWN;
				}
		}


    virtual unsigned int getTotalStackSize()
    {
        return stackSize_;
    }

    virtual unsigned int getUsedStackSize()
    {
        if (threadId_ == nullptr)
            return 0;

        uint32_t freeSpace = osThreadGetStackSpace(threadId_);
        if (freeSpace == 0xFFFFFFFFU)
            return 0;

        if (freeSpace >= stackSize_)
            return 0;

        return stackSize_ - freeSpace;
    }

	protected:
    virtual void sleep(unsigned int time)
    {
        osDelay(time);
    }
};

} // namespace osapi

#endif // OSAPI_THREAD_RTX_H
