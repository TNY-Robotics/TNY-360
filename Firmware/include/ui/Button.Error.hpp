#pragma once

#include "common/Error.hpp"

namespace ButtonErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
    };

    enum class CodeID : uint8_t
    {
        GPIOConfigureFailed = 0x01,
        TaskCreateFailed = 0x02,
    };

    /** <API_REF>
     * @error 0x1A010101 GPIOConfigureFailed
     * @desc The button GPIO could not be configured.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The GPIO configuration error code.
     */
    class ErrorEventGPIOConfigureFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventGPIOConfigureFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Button, SubmoduleID::Initialization, CodeID::GPIOConfigureFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x1A010201 TaskCreateFailed
     * @desc The button polling task could not be created.
     * @fix This is probably a firmware bug, a FreeRTOS configuration issue, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The FreeRTOS task creation result.
     */
    class ErrorEventTaskCreateFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventTaskCreateFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::Button, SubmoduleID::Initialization, CodeID::TaskCreateFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}
