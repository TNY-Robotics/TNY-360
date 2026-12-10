#pragma once

#include "common/Error.hpp"

namespace WiFiErrors
{
    enum class SubmoduleID : uint8_t
    {
        Initialization = 0x01,
        Scan = 0x02,
        Connection = 0x03,
        AccessPoint = 0x04,
        Credentials = 0x05,
    };

    enum class InitializationCodeID : uint8_t
    {
        NVSOpenFailed = 0x01,
        NetifInitFailed = 0x02,
        EventLoopInitFailed = 0x03,
        WiFiInitFailed = 0x04,
        WiFiHandlerRegisterFailed = 0x05,
        IPHandlerRegisterFailed = 0x06,
    };

    enum class ScanCodeID : uint8_t
    {
        ScanCallbackMissing = 0x01,
        ScanFailed = 0x02,
        ScanRecordsReadFailed = 0x03,
        ScanAlreadyRunning = 0x04,
        ScanSetModeFailed = 0x05,
        ScanSetConfigFailed = 0x06,
        ScanPowerSaveDisableFailed = 0x07,
        ScanWiFiStartFailed = 0x08,
        ScanStartFailed = 0x09,
    };

    enum class ConnectionCodeID : uint8_t
    {
        DisconnectInvalidState = 0x01,
        ConnectSetModeFailed = 0x02,
        ConnectSetConfigFailed = 0x03,
        ConnectPowerSaveDisableFailed = 0x04,
        ConnectWiFiStartFailed = 0x05,
        DisconnectFailed = 0x06,
        DisconnectWiFiStopFailed = 0x07,
        ErrorEventGetSTAMacFailed = 0x08,
    };

    enum class AccessPointCodeID : uint8_t
    {
        StartAPInvalidArguments = 0x01,
        StopAPInvalidState = 0x02,
        StartAPSetModeFailed = 0x03,
        StartAPSetConfigFailed = 0x04,
        StartAPPowerSaveDisableFailed = 0x05,
        StartAPWiFiStartFailed = 0x06,
        StopAPWiFiStopFailed = 0x07,
        StartAPFallbackFailed = 0x08,
        ErrorEventGetAPMacFailed = 0x09,
    };

    enum class CredentialsCodeID : uint8_t
    {
        LoadCredentialsNVSHandleMissing = 0x01,
        SaveCredentialsNVSHandleMissing = 0x02,
        EraseCredentialsNVSHandleMissing = 0x03,
        SSIDReadFailed = 0x04,
        PasswordReadFailed = 0x05,
        SSIDWriteFailed = 0x06,
        PasswordWriteFailed = 0x07,
        SSIDEraseFailed = 0x08,
        PasswordEraseFailed = 0x09,
        CredentialsMissingFallback = 0x0A,
        CredentialsSaveFailed = 0x0B,
    };

    /** <API_REF>
     * @error 0x12010101 NVSOpenFailed
     * @desc The Wi-Fi NVS namespace could not be opened.
     * @fix Check the below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventNVSOpenFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNVSOpenFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::NVSOpenFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12010201 NetifInitFailed
     * @desc The network interface layer could not be initialized for Wi-Fi.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventNetifInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventNetifInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::NetifInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12010301 EventLoopInitFailed
     * @desc The default event loop could not be initialized for Wi-Fi.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventEventLoopInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventEventLoopInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::EventLoopInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12010401 WiFiInitFailed
     * @desc The Wi-Fi driver could not be initialized.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWiFiInitFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWiFiInitFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::WiFiInitFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12010501 WiFiHandlerRegisterFailed
     * @desc The Wi-Fi event handler could not be registered.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventWiFiHandlerRegisterFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventWiFiHandlerRegisterFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::WiFiHandlerRegisterFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12010601 IPHandlerRegisterFailed
     * @desc The IP event handler could not be registered.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventIPHandlerRegisterFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventIPHandlerRegisterFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Initialization, InitializationCodeID::IPHandlerRegisterFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020101 ScanCallbackMissing
     * @desc The scan-complete event has no registered callback.
     * @fix This is probably a firmware bug. If you are a developer, make sure to register a callback when calling the scan function. If not, please report this issue.
     */
    class ErrorEventScanCallbackMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventScanCallbackMissing() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanCallbackMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12020201 ScanFailed
     * @desc The Wi-Fi access-point scan failed.
     * @fix This is probably a firmware bug, a network problem, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020301 ScanRecordsReadFailed
     * @desc The scanned access-point records could not be retrieved.
     * @fix This is probably a firmware bug, a network problem, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanRecordsReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanRecordsReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanRecordsReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020401 ScanAlreadyRunning
     * @desc A Wi-Fi scan was requested while another scan is active.
     * @fix This is probably a firmware bug. if you are a developer, make sure to not call the scan function while a scan is already running. If not, please report this issue.
     */
    class ErrorEventScanAlreadyRunning : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventScanAlreadyRunning() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanAlreadyRunning, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12020501 ScanSetModeFailed
     * @desc Station mode could not be configured for scanning.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanSetModeFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanSetModeFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanSetModeFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020601 ScanSetConfigFailed
     * @desc The station scan configuration could not be set.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanSetConfigFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanSetConfigFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanSetConfigFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020701 ScanPowerSaveDisableFailed
     * @desc Power save could not be disabled for scanning.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanPowerSaveDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanPowerSaveDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanPowerSaveDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020801 ScanWiFiStartFailed
     * @desc The Wi-Fi driver could not be started for scanning.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanWiFiStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanWiFiStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanWiFiStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12020901 ScanStartFailed
     * @desc The Wi-Fi scan request could not be started.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventScanStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventScanStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Scan, ScanCodeID::ScanStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030101 DisconnectInvalidState
     * @desc disconnectFromAP was called while Wi-Fi was not connected.
     * @fix This is probably a firmware bug. If you are a developer, double-check the Wi-Fi life-cycle state. If not, please report this issue.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDisconnectInvalidState : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDisconnectInvalidState(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::DisconnectInvalidState, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030201 ConnectSetModeFailed
     * @desc Station mode could not be configured for connection.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventConnectSetModeFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventConnectSetModeFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::ConnectSetModeFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030301 ConnectSetConfigFailed
     * @desc The station connection configuration could not be set.
     * @fix This is probably a firmware bug, a wrong configuration, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventConnectSetConfigFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventConnectSetConfigFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::ConnectSetConfigFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030401 ConnectPowerSaveDisableFailed
     * @desc Power save could not be disabled for station connection.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventConnectPowerSaveDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventConnectPowerSaveDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::ConnectPowerSaveDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030501 ConnectWiFiStartFailed
     * @desc The Wi-Fi driver could not be started for station connection.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventConnectWiFiStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventConnectWiFiStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::ConnectWiFiStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030601 DisconnectFailed
     * @desc The station connection could not be disconnected.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDisconnectFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDisconnectFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::DisconnectFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030701 DisconnectWiFiStopFailed
     * @desc The Wi-Fi driver could not be stopped after disconnecting.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventDisconnectWiFiStopFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventDisconnectWiFiStopFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::DisconnectWiFiStopFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12030801 GetSTAMacFailed
     * @desc The station MAC address could not be retrieved.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventGetSTAMacFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventGetSTAMacFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Connection, ConnectionCodeID::ErrorEventGetSTAMacFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040101 StartAPInvalidArguments
     * @desc The access point was started with invalid SSID or password arguments.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     */
    class ErrorEventStartAPInvalidArguments : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventStartAPInvalidArguments() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPInvalidArguments, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12040201 StopAPInvalidState
     * @desc stopAP was called while the access point was not started.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStopAPInvalidState : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStopAPInvalidState(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StopAPInvalidState, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040301 StartAPSetModeFailed
     * @desc Access-point mode could not be configured.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStartAPSetModeFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStartAPSetModeFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPSetModeFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040401 StartAPSetConfigFailed
     * @desc The access-point configuration could not be set.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStartAPSetConfigFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStartAPSetConfigFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPSetConfigFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040501 StartAPPowerSaveDisableFailed
     * @desc Power save could not be disabled for access-point mode.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStartAPPowerSaveDisableFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStartAPPowerSaveDisableFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPPowerSaveDisableFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040601 StartAPWiFiStartFailed
     * @desc The Wi-Fi driver could not be started for access-point mode.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStartAPWiFiStartFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStartAPWiFiStartFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPWiFiStartFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040701 StopAPWiFiStopFailed
     * @desc The Wi-Fi driver could not be stopped for access-point mode.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below errors for more details.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStopAPWiFiStopFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStopAPWiFiStopFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StopAPWiFiStopFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040801 StartAPFallbackFailed
     * @desc The access point could not be started after a station connection failed.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventStartAPFallbackFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventStartAPFallbackFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::StartAPFallbackFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12040901 ErrorEventGetAPMacFailed
     * @desc The access point MAC address could not be retrieved.
     * @fix This is probably a firmware bug or a chip-specific issue. Try erasing the flash and flashing the firmware again. If the issue persists, you may need to replace the ESP32-S3 chip.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventGetAPMacFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventGetAPMacFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::AccessPoint, AccessPointCodeID::ErrorEventGetAPMacFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050101 LoadCredentialsNVSHandleMissing
     * @desc Stored Wi-Fi credentials could not be loaded because the NVS handle is missing.
     * @fix This is probably a firmware bug. If you are a developer, make sure the NVS handle is properly initialized before loading credentials. If not, please report this issue.
     */
    class ErrorEventLoadCredentialsNVSHandleMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventLoadCredentialsNVSHandleMissing() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::LoadCredentialsNVSHandleMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12050201 SaveCredentialsNVSHandleMissing
     * @desc Wi-Fi credentials could not be saved because the NVS handle is missing.
     * @fix This is probably a firmware bug. If you are a developer, make sure the NVS handle is properly initialized before saving credentials. If not, please report this issue.
     */
    class ErrorEventSaveCredentialsNVSHandleMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventSaveCredentialsNVSHandleMissing() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::SaveCredentialsNVSHandleMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12050301 EraseCredentialsNVSHandleMissing
     * @desc Wi-Fi credentials could not be erased because the NVS handle is missing.
     * @fix This is probably a firmware bug. If you are a developer, make sure the NVS handle is properly initialized before erasing credentials. If not, please report this issue.
     */
    class ErrorEventEraseCredentialsNVSHandleMissing : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventEraseCredentialsNVSHandleMissing() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::EraseCredentialsNVSHandleMissing, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12050401 SSIDReadFailed
     * @desc The stored Wi-Fi SSID could not be read from NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventSSIDReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSSIDReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::SSIDReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050501 PasswordReadFailed
     * @desc The stored Wi-Fi password could not be read from NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPasswordReadFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPasswordReadFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::PasswordReadFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050601 SSIDWriteFailed
     * @desc The Wi-Fi SSID could not be written to NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventSSIDWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSSIDWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::SSIDWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050701 PasswordWriteFailed
     * @desc The Wi-Fi password could not be written to NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPasswordWriteFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPasswordWriteFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::PasswordWriteFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050801 SSIDEraseFailed
     * @desc The stored Wi-Fi SSID could not be erased from NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventSSIDEraseFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventSSIDEraseFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::SSIDEraseFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050901 PasswordEraseFailed
     * @desc The stored Wi-Fi password could not be erased from NVS.
     * @fix This is probably a firmware bug, or a chip-specific issue. Check below error for more information.
     * @payload status int32 The relevant error code, state, or operation value.
     */
    class ErrorEventPasswordEraseFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventPasswordEraseFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::PasswordEraseFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };

    /** <API_REF>
     * @error 0x12050A01 CredentialsMissingFallback
     * @desc WiFi::connectToAP was called without providing SSID and password, and no stored credentials were found.
     * @fix This is probably a firmware bug. Check for firmware updates or report the issue to the firmware developers. 
     */
    class ErrorEventCredentialsMissingFallback : public Error::ErrorEventBuilder
    {
    public:
        ErrorEventCredentialsMissingFallback() :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::CredentialsMissingFallback, Error::ErrorSeverity::Trace)
        {
        }
    };

    /** <API_REF>
     * @error 0x12050B01 CredentialsSaveFailed
     * @desc The stored Wi-Fi credentials could not be saved after AP connection.
     * @fix Check below error for more information.
     * @payload status int32 The credential-save status.
     */
    class ErrorEventCredentialsSaveFailed : public Error::ErrorEventBuilder
    {
    public:
        explicit ErrorEventCredentialsSaveFailed(int32_t status) :
            ErrorEventBuilder(Error::ModuleID::WiFi, SubmoduleID::Credentials, CredentialsCodeID::CredentialsSaveFailed, Error::ErrorSeverity::Trace)
        {
            appendPayload(status);
        }
    };
}
