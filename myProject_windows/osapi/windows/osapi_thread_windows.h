#ifndef OSAPI_THREAD_WINDOWS_H
#define OSAPI_THREAD_WINDOWS_H

#include "windows.h"
#include <stdlib.h>
#include "windows_proc_info.h"

namespace osapi {

/** Thread interface implementation for Windows. */
class Thread : public ThreadInterface {
    private:
    const char* name;
    int priority;
    unsigned int stackSize;
    unsigned int usedStack;
    Joinable joinable;
    HANDLE handle;
    ThreadState state;

    static DWORD entry_function(void* arg) {
        Thread* thread = static_cast<Thread*>(arg);
        thread->state = INACTIVE;
        if(thread) {
            thread->state = RUNNING;
            // Assume worst case scenario
            thread->usedStack = thread->stackSize;
            thread->job();
        }
        thread->state = INACTIVE;

        return 0;
    }

    public:
        Thread(int priority, unsigned int stackSize, Joinable joinable, const char* name = "unnamed") :   
        name(name), priority(priority), stackSize(stackSize), joinable(joinable), handle(nullptr), state(INACTIVE), usedStack(stackSize)  {}
        
        virtual ~Thread() { 
            if(handle) {
                // joinable means that we can wait for this thread, if something is not joinable then we do not have permission
                // for waiting even if thread is in FINISHED state
                if(joinable == JOINABLE) {
                    WaitForSingleObject(handle, INFINITE);
                }
                CloseHandle(handle);
                handle = nullptr;
                
            }
        }

        virtual bool run() {
            if(handle != nullptr) {
                return false;
            }

            handle = CreateThread(nullptr, stackSize, Thread::entry_function, this, 0, nullptr);
            if(stackSize == 0) {
                this->stackSize = 1024 * 1024;
            } 

            if(handle) {
                state = RUNNING;
                SetThreadPriority(handle, priority);
                return true;
            }
            return false;
        }
        
        virtual bool isRunning() {
            if(!handle) return false;
            return state == RUNNING;
        }

        virtual bool join(unsigned int timeout) {
            if(joinable == JOINABLE && handle) {
                if(WaitForSingleObject(handle, timeout) == WAIT_OBJECT_0) {
                    state = INACTIVE;
                    return true;
                }
            }
            return false;
        }

        virtual bool isJoinable() {
            if(!handle) return false;
            return joinable == JOINABLE;
        }

        virtual bool suspend() {
            if(state != SUSPENDED && handle) {
                if(SuspendThread(handle) == ((DWORD) - 1)) return false;
                state = SUSPENDED;
                return true;
            }
            return false;
        }

        virtual bool resume() {
            if(state == SUSPENDED && handle) {
                if(ResumeThread(handle) == (DWORD) - 1) return false;
                state = RUNNING;
                return true; 
            }
            return false;
        }

        virtual bool setPriority(int priority) {
            this->priority = priority;
            SetThreadPriority(handle, priority);
            return true;
        }

        virtual int getPriority() {
            return priority;
        }
        
        virtual const char* getName() {
            return name;
        }

        virtual ThreadState getState() {
            if (handle == nullptr)
                return INACTIVE;

            DWORD w = WaitForSingleObject(handle, 0);
            if (w == WAIT_OBJECT_0)
                return INACTIVE;

            WindowsProcInfo procInfo;

            if (procInfo.Capture() != STATUS_SUCCESS)
                return UNKNOWN;

            SYSTEM_PROCESS_INFORMATION* processInfo =
                procInfo.FindProcessByPid(GetCurrentProcessId());
            if (!processInfo)
                return UNKNOWN;

            SYSTEM_THREAD_INFORMATION* threadInfo =
                procInfo.FindThreadByTid(processInfo, GetThreadId(handle));

            if (!threadInfo) {
                DWORD w2 = WaitForSingleObject(handle, 0);
                if (w2 == WAIT_OBJECT_0)
                    return INACTIVE;
                return UNKNOWN;
            }

            switch (threadInfo->ThreadState) {
                case StateInitialized:
                    return INACTIVE;

                case StateReady:
                case StateStandby:
                    return READY;

                case StateRunning:
                    return RUNNING;

                case StateTransition:
                    return BLOCKED;

                case StateWait:
                    return (threadInfo->WaitReason == Suspended) ? SUSPENDED : BLOCKED;

                case StateTerminated:
                    return INACTIVE;

                default:
                    return UNKNOWN;
            }
        }

        virtual unsigned int getTotalStackSize() {
            return stackSize;
        }

        virtual unsigned int getUsedStackSize() {
            return usedStack;
        }

    protected:
        virtual void sleep(unsigned int time) {
            Sleep(time);
        }
};

} // namespace osapi

#endif // OSAPI_THREAD_WINDOWS_H
