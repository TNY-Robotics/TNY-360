#pragma once
#include "network/protocol/Protocol.hpp"
#include "common/BinaryReader.hpp"
#include "common/BinaryWriter.hpp"
#include "common/SysStats.hpp"
#include "common/Log.hpp"
#include "Robot.hpp"
#include <esp_system.h>

namespace Protocol
{
namespace System
{
    constexpr uint8_t MODULE_ID = 0x00;

    /** <API_REF>
     * @type Version
     * @desc Version information.
     * @field major uint8 Major version number.
     * @field minor uint8 Minor version number.
     * @field patch uint8 Patch version number.
     */

    /** <API_REF>
     * @module system 0x00
     * @action ping 0x00
     * @desc Pings the robot to check connection status.
     * @result protocol_version Version Protocol version (major, minor, patch).
     * @result firmware_version Version Firmware version (major, minor, patch).
     * @impl done
     */
    static void Ping(const RequestContext& ctx, const uint8_t* payload)
    {
        uint8_t versions[6];
        versions[0] = PROTOCOL_VERSION[0];
        versions[1] = PROTOCOL_VERSION[1];
        versions[2] = PROTOCOL_VERSION[2];

        int major = 0, minor = 0, patch = 0;
        sscanf(FIRMWARE_VERSION, "%d.%d.%d", &major, &minor, &patch);
        versions[3] = (uint8_t)major;
        versions[4] = (uint8_t)minor;
        versions[5] = (uint8_t)patch;

        ctx.respond(ResponseStatus::Ok, versions, sizeof(versions));
    }

    /** <API_REF>
     * @module system 0x00
     * @action getStatistics 0x01
     * @desc Gets system statistics including temperature, CPU usage, and RAM usage.
     * @result temp_c float32 Current temperature in Celsius.
     * @result cpu_usage CPUUsage Current CPU usage statistics.
     * @result ram_usage RAMUsage Current RAM usage statistics.
     * @impl done
     */
    static void GetStatistics(const RequestContext& ctx, const uint8_t* payload)
    {
        float temp_c = SysStats::GetTemperature();
        SysStats::CPUUsage cpu_usage = SysStats::GetCPUUsage();
        SysStats::RAMUsage ram_usage = SysStats::GetRAMUsage();

        uint8_t result[sizeof(temp_c) + sizeof(cpu_usage) + sizeof(ram_usage)];
        size_t offset = 0;
        memcpy(result + offset, &temp_c, sizeof(temp_c));       offset += sizeof(temp_c);
        memcpy(result + offset, &cpu_usage, sizeof(cpu_usage)); offset += sizeof(cpu_usage);
        memcpy(result + offset, &ram_usage, sizeof(ram_usage)); offset += sizeof(ram_usage);

        ctx.respond(ResponseStatus::Ok, result, sizeof(result));
    }

    /** <API_REF>
     * @module system 0x00
     * @action reboot 0x02
     * @desc Reboots the robot.
     * @impl done
     */
    static void Reboot(const RequestContext& ctx, const uint8_t* payload)
    {
        ctx.respond(ResponseStatus::Ok);
        esp_restart();
    }

    /** <API_REF>
     * @module system 0x00
     * @action getNbLogLines 0x03
     * @desc Gets the number of log lines.
     * @result count uint8 Number of log lines.
     * @impl done
     */
    static void GetNbLogLines(const RequestContext& ctx, const uint8_t* payload)
    {
        uint8_t logCount = ::Log::Count();
        ctx.respond(ResponseStatus::Ok, (uint8_t*) &logCount, sizeof(logCount));
    }

    /** <API_REF>
     * @module system 0x00
     * @action getLogLine 0x04
     * @desc Gets a specific log line by index.
     * @arg index uint8 Index of the log line to retrieve (0-based).
     * @result line Log::LineInfo Log line structure (see Log::LineInfo).
     * @impl done
     */
    static void GetLogLine(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t index;
        if (reader.read(index) != Status::Ok) { ctx.respond(ResponseStatus::InvalidArgs); return; }

        const ::Log::LineInfo& line = ::Log::GetLine(index);

        uint8_t buffer[256];
        BinaryWriter writer(buffer, sizeof(buffer));
        if (writer.write<uint32_t>(line.timestampMs) != Status::Ok)   { ctx.respond(ResponseStatus::UnknownError); return; }
        if (writer.write<uint8_t>((uint8_t)line.level) != Status::Ok) { ctx.respond(ResponseStatus::UnknownError); return; }
        if (writer.write<uint8_t>(line.indent) != Status::Ok)         { ctx.respond(ResponseStatus::UnknownError); return; }
        if (writer.writeString(line.tag) != Status::Ok)               { ctx.respond(ResponseStatus::UnknownError); return; }
        if (writer.writeString(line.message) != Status::Ok)           { ctx.respond(ResponseStatus::UnknownError); return; }

        ctx.respond(ResponseStatus::Ok, buffer, writer.getOffset());
    }

    /** <API_REF>
     * @module system 0x00
     * @action setControlMode 0x05
     * @desc Set the control mode of the robot (e.g., body, leg, joint, motor).
     * @arg mode ControlMode Control mode to set for the robot.
     * @impl done
     */
    static void SetControlMode(const RequestContext& ctx, const uint8_t* payload)
    {
        BinaryReader reader(payload, ctx.expected_len);

        uint8_t mode;
        if (reader.read(mode) != Status::Ok)
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }
        
        if (mode > static_cast<uint8_t>(ControlMode::Motors))
        {
            ctx.respond(ResponseStatus::InvalidArgs);
            return;
        }

        // FIXME : Implement control mode switching logic here
        ControlMode controlMode = static_cast<ControlMode>(mode);
        Robot::GetInstance().getControlLoop().setControlMode(controlMode);

        ctx.respond(ResponseStatus::Ok);
    }

    /** <API_REF>
     * @module system 0x00
     * @action getControlMode 0x06
     * @desc Gets the current control mode of the robot.
     * @result mode ControlMode The current control mode of the robot.
     * @impl done
     */
    static void GetControlMode(const RequestContext& ctx, const uint8_t* payload)
    {
        ControlMode mode = Robot::GetInstance().getControlLoop().getControlMode();
        ctx.respond(ResponseStatus::Ok, (uint8_t*) &mode, sizeof(mode));
    }


    static ActionCallback actions[] = {
        Ping,                      // 0x00
        GetStatistics,             // 0x01
        Reboot,                    // 0x02
        GetNbLogLines,             // 0x03
        GetLogLine,                // 0x04
        SetControlMode,            // 0x05
        GetControlMode,            // 0x06
    };

    static void Register(Dispatcher& dispatcher)
    {
        dispatcher.registerModule(MODULE_ID, actions, sizeof(actions));
    }
}
}