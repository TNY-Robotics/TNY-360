#pragma once

#include "common/Error.hpp"

namespace RPCErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Runtime = 0x02,
    };

    enum class InitializationCodeID : uint8_t
    {
        QueueCreateFailed = 0x01,
        ExecutorCreateFailed = 0x02,
    };

    enum class RuntimeCodeID : uint8_t
    {
        RequestQueueFull = 0x01,
    };

    /** <API_REF>
     * @error 0x1D010101 QueueCreateFailed
     * @desc The RPC request queue could not be created.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     */
    class ErrorEventQueueCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventQueueCreateFailed() :
            ErrorEventBuilder(Error::ModuleID::RPC, SubmoduleID::Initialization, InitializationCodeID::QueueCreateFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1D010201 ExecutorCreateFailed
     * @desc The RPC executor task could not be created.
     * @fix This is likely a bug in the firmware, or a chip-specific issue. Check the below error for more information.
     */
    class ErrorEventExecutorCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventExecutorCreateFailed() :
            ErrorEventBuilder(Error::ModuleID::RPC, SubmoduleID::Initialization, InitializationCodeID::ExecutorCreateFailed, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1D020101 RequestQueueFull
     * @desc The RPC request queue is full and cannot accept another job.
     * @fix This is likely a bug in the firmware. If you are a developer, check that the RPC request queue is not being filled faster than it can be processed. If you are a user, please report this issue.
     */
    class ErrorEventRequestQueueFull : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventRequestQueueFull() :
            ErrorEventBuilder(Error::ModuleID::RPC, SubmoduleID::Runtime, RuntimeCodeID::RequestQueueFull, Error::ErrorSeverity::Trace)
        {
        }
    };
}
