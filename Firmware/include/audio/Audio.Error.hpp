#pragma once

#include "common/Error.hpp"

namespace AudioErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
    };

    enum class CodeID : uint8_t
    {
        MicrophoneFactoryUnavailable = 0x01,
        SpeakerFactoryUnavailable = 0x02,
    };

    /** <API_REF>
     * @error 0x1E010102 MicrophoneFactoryUnavailable
     * @desc The audio manager could not obtain a microphone implementation.
     * @fix This is likely a bug in the firmware, or a wrong configuration (microphone type not supported or disabled). Check the below error for more information.
     */
    class ErrorEventMicrophoneFactoryUnavailable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventMicrophoneFactoryUnavailable() :
            ErrorEventBuilder(Error::ModuleID::Audio, SubmoduleID::Initialization, CodeID::MicrophoneFactoryUnavailable, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x1E010202 SpeakerFactoryUnavailable
     * @desc The audio manager could not obtain a speaker implementation.
     * @fix This is likely a bug in the firmware, or a wrong configuration (speaker type not supported or disabled). Check the below error for more information.
     */
    class ErrorEventSpeakerFactoryUnavailable : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventSpeakerFactoryUnavailable() :
            ErrorEventBuilder(Error::ModuleID::Audio, SubmoduleID::Initialization, CodeID::SpeakerFactoryUnavailable, Error::ErrorSeverity::Trace)
        {
        }
    };
}
