#include "common/I2C.hpp"
#include "common/Log.hpp"
#include "common/geometry.hpp"
#include "locomotion/IMU.Error.hpp"
#include "locomotion/IMUMPU.hpp"
#include "settings/Settings.hpp"
#include "mpu6050.h"

static mpu6050_handle_t mpu_handle;

Status IMUMPU::init()
{
    LOG_SCOPE(TAG, "IMUMPU::Init");

    if (initialized) return Status::Ok;
    
    if (Status err = I2C::Init(); err != Status::Ok)
    {
        Error::RegisterErrorEvent(ErrorEventI2CInitFailed());
        return err;
    }

    if (Status err = this->init_nvs(); err != Status::Ok)
    {
        return err;
    }
    if (Status err = this->load_calib_from_nvs(); err != Status::Ok)
    {
        LOG_WARNING(TAG, "Failed to load calibration data from NVS, using default calibration");
        Error::RegisterErrorEvent(IMUErrors::ErrorEventStoredCalibrationUnavailable(static_cast<int32_t>(err)));
    }

    mpu6050_info_t mpu_info = {
        .address = static_cast<uint16_t>(Settings::GetConfig().imu.i2c_address),
        .clock_speed = static_cast<uint32_t>(Settings::GetConfig().imu.i2c_clock_speed),
    };

    LOG_INFO(TAG, "Initializing MPU6050 with I2C address 0x%02X and clock speed %d Hz", mpu_info.address, mpu_info.clock_speed);
    if (esp_err_t err = mpu6050_create(I2C::handle_primary, mpu_info, &mpu_handle); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to create MPU6050 handle with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventCreateFailed(err));
        return Status::Failure;
    }
    
    // Note : Resetting it so it's in a known state
    if (esp_err_t err = mpu6050_reset(mpu_handle); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to reset MPU6050 with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventResetFailed(err));
        return Status::Failure;
    }

    mpu6050_config_t mpu_config = MPU6050_DEFAULT_CONFIG();
    mpu_config.wake_auto = false; // We'll do that manually after configuration

    if (esp_err_t err = mpu6050_config(&mpu_handle, mpu_config); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to configure MPU6050 with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventConfigFailed(err));
        return Status::Failure;
    }

    if (esp_err_t err = mpu6050_wake_up(mpu_handle); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to wake up MPU6050 with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventWakeUpFailed(err));
        return Status::Failure;
    }

    initialized = true;
    return Status::Ok;
}

Status IMUMPU::deinit()
{
    if (esp_err_t err = mpu6050_delete(mpu_handle); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to delete MPU6050 handle with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventDeleteFailed(err));
        return Status::Failure;
    }
    initialized = false;
    return Status::Ok;
}

Status IMUMPU::provide_data(Vec3f &accel, Vec3f &angular_vel)
{
    mpu6050_accel_value_t value_accel;
    mpu6050_gyro_value_t value_gyro;

    if (esp_err_t err = mpu6050_get_all(mpu_handle, &value_accel, &value_gyro, nullptr); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to read sensor data from MPU6050 with error: 0x%0x", err);
        Error::RegisterErrorEvent(ErrorEventReadDataFailed(err));
        return Status::Failure;
    }

    // NOTE : MPU6050 accel values are inverted compared to the body frame, thus the negation here
    //        (it returns the force applied to the sensor, not the acceleration of the sensor itself)
    accel.x = value_accel.accel_x * IMU::GRAVITY;
    accel.y = value_accel.accel_y * IMU::GRAVITY;
    accel.z = value_accel.accel_z * IMU::GRAVITY;

    angular_vel.x = DEG_TO_RAD(value_gyro.gyro_x);
    angular_vel.y = DEG_TO_RAD(value_gyro.gyro_y);
    angular_vel.z = DEG_TO_RAD(value_gyro.gyro_z);

    return Status::Ok;
}
