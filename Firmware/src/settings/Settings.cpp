#include "settings/Settings.hpp"
#include "common/LittleFS.hpp"
#include "common/Log.hpp"
#include "common/NVS.hpp"
#include "esp_system.h"
#include "settings/versionDetection.hpp"
#include "settings/V1.hpp"
#include "settings/V2.hpp"
#include "settings/Settings.Error.hpp"
#include <cstdint>
#include <fstream>

namespace Settings
{
    RobotConfig config;
    bool initialized = false;

    constexpr const char* ROBOT_NVS_NAMESPACE = "settings";
    constexpr const char* ROBOT_VERSION_KEY = "hw_ver";
    constexpr uint8_t ROBOT_VERSION_V1 = 1;
    constexpr uint8_t ROBOT_VERSION_V2 = 2;

    /// INTERNAL
    Status __save();
    Status __load();

    Status __get_robot_version(RobotVersion& version)
    {
        NVS::Handle* nvsHandle = nullptr;
        if (Status err = NVS::Open(ROBOT_NVS_NAMESPACE, &nvsHandle); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to open NVS for robot version, Error : %s", StatusToString(err));
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventNVSOpenFailed(static_cast<int32_t>(err)));
            return err;
        }

        uint8_t storedVersion = 0;
        Status readStatus = nvsHandle->get(ROBOT_VERSION_KEY, storedVersion);
        if (readStatus == Status::Ok)
        {
            NVS::Close(nvsHandle);
            if (storedVersion == ROBOT_VERSION_V1)
            {
                version = RobotVersion::V1;
                LOG_INFO(TAG, "Loaded robot version V1 from NVS");
                return Status::Ok;
            }
            if (storedVersion == ROBOT_VERSION_V2)
            {
                version = RobotVersion::V2;
                LOG_INFO(TAG, "Loaded robot version V2 from NVS");
                return Status::Ok;
            }

            LOG_ERROR(TAG, "Invalid robot version value in NVS: %u", storedVersion);
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventInvalidVersion(storedVersion));
            return Status::Failure;
        }

        if (readStatus != Status::NotFound)
        {
            NVS::Close(nvsHandle);
            LOG_ERROR(TAG, "Failed to read robot version from NVS, Error : %s", StatusToString(readStatus));
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventVersionReadFailed(static_cast<int32_t>(readStatus)));
            return readStatus;
        }

        LOG_INFO(TAG, "No robot version saved in NVS; detecting hardware");
        if (Status err = detectRobotVersion(version); err != Status::Ok)
        {
            NVS::Close(nvsHandle);
            return err;
        }

        uint8_t versionToStore;
        if (version == RobotVersion::V1)
        {
            versionToStore = ROBOT_VERSION_V1;
        }
        else if (version == RobotVersion::V2)
        {
            versionToStore = ROBOT_VERSION_V2;
        }
        else
        {
            NVS::Close(nvsHandle);
            return Status::Ok;
        }

        if (Status err = nvsHandle->set(ROBOT_VERSION_KEY, versionToStore); err != Status::Ok)
        {
            LOG_WARNING(TAG, "Couldn't save robot version to NVS, Error : %s; it will be detected again next boot", StatusToString(err));
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventVersionWriteFailed(static_cast<int32_t>(err)));
        }
        else
        {
            LOG_INFO(TAG, "Saved robot version %s to NVS", version == RobotVersion::V1 ? "V1" : "V2");
        }

        NVS::Close(nvsHandle);
        return Status::Ok;
    }

    Status Init()
    {
        if (initialized) return Status::Ok;

        RobotVersion detectedVersion;
        if (Status err = __get_robot_version(detectedVersion); err != Status::Ok)
        {
            LOG_ERROR(TAG, "Failed to detect robot version, Error : %s", StatusToString(err));
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventVersionDetectFailed(static_cast<int32_t>(err)));
            return err;
        }

        if (detectedVersion == RobotVersion::V1)
        {
            config = CONFIG_V1;
        }
        else if (detectedVersion == RobotVersion::V2)
        {
            config = CONFIG_V2;
        }
        else
        {
            LOG_ERROR(TAG, "Failed to detect robot version, unknown version");
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventVersionUnknown(static_cast<int32_t>(detectedVersion)));
            return Status::NotFound;
        }

        if (Status err = LittleFS::Init(); err != Status::Ok)
        {
            // Error already logged in LittleFS::Init(), no need to log again here
            return err;
        }

        // First load the settings from the settings.json file in userdata (if it exists)
        if (Status err = __load(); err != Status::Ok)
        {
            // NOTE : Error logged in __load(), no need to log again here
            return err;
        }

        // Save it directly
        // WHY ? Because in case of new setting fields, we want to make sure the settings.json file is updated with the new fields :)
        // FIXME : There's a problem in this workflow here, we should check if the file changed before saving it (+ other things i don't remember, good luck future me)
        if (Status err = __save(); err != Status::Ok)
        {
            // NOTE : Error logged in __load(), no need to log again here
            return err;
        }

        initialized = true;
        return Status::Ok;
    }
    
    Status Deinit()
    {
        return Status::Ok;
    }

    bool IsInitialized()
    {
        return initialized;
    }
    
    RobotConfig GetConfig()
    {
        return config;
    }
    
    Status SaveAndReboot()
    {
        if (Status err = __save(); err != Status::Ok)
        {
            return err;
        }
        esp_restart();
        return Status::Ok;
    }

    Status __load()
    {
        // Try and load the settings.json file in userdata
        size_t fileSize = 0;
        char path[32];
        snprintf(path, sizeof(path), "%s/settings.json", LittleFS::USERDATA_ROOT_FOLDER);
        if (Status err = LittleFS::GetFileSize(path, fileSize); err != Status::Ok)
        {
            // File doesn't exist, create a new one with default settings
            if (Status err = __save(); err != Status::Ok)
            {
                return err;
            }
            // Nothing to do, it will match the current settings
            return Status::Ok;
        }

        // File exists, load it
        std::ifstream inputFile(path);
        if (!inputFile.is_open())
        {
            LOG_ERROR(TAG, "Failed to open settings file for reading: %s", path);
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventSettingsFileOpenReadFailed());
            return Status::Failure;
        }
        config.loadFromStream(inputFile);
        inputFile.close();
        return Status::Ok;
    }
    
    Status __save()
    {
        // First copy the current settings into .bak file
        size_t fileSize = 0;
        char from_path[32];
        char to_path[32];
        snprintf(from_path, sizeof(from_path), "%s/settings.json", LittleFS::USERDATA_ROOT_FOLDER);
        snprintf(to_path, sizeof(to_path), "%s/settings.json.bak", LittleFS::USERDATA_ROOT_FOLDER);

        // If the original file exists, copy it to the backup file
        if (Status err = LittleFS::GetFileSize(from_path, fileSize); err == Status::Ok)
        {
            if (FILE* fromFile = fopen(from_path, "rb"))
            {
                if (FILE* toFile = fopen(to_path, "wb"))
                {
                    char buffer[256];
                    size_t bytesRead;
                    while ((bytesRead = fread(buffer, 1, sizeof(buffer), fromFile)) > 0)
                    {
                        fwrite(buffer, 1, bytesRead, toFile);
                    }
                    fclose(toFile);
                }
                fclose(fromFile);
            }
        }

        // Now, save the current settings to the original file (sexy content streaming here that's cool)
        std::ofstream outputFile(from_path);
        if (!outputFile.is_open())
        {
            LOG_ERROR(TAG, "Failed to open settings file for writing: %s", from_path);
            Error::RegisterErrorEvent(SettingsErrors::ErrorEventSettingsFileOpenWriteFailed());
            return Status::Failure;
        }
        RobotConfig currentConfig = GetConfig();
        currentConfig.saveToStream(outputFile);
        outputFile.close();
        return Status::Ok;
    }
}
