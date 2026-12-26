#pragma once
#include <ArduinoJson.h>
#include <iostream>

struct I2CBusConfig {
    int gpio_sda;
    int gpio_scl;
};

struct I2CConfig {
    I2CBusConfig primary;
    I2CBusConfig secondary;
};

enum class SpeakerType {
    SPEAKER_PDM,
    SPEAKER_I2S,
    SPEAKER_NONE
};

struct SpeakerPDMConfig {
    int gpio_out;
};

struct SpeakerI2SConfig {
    int gpio_clk;
    int gpio_ws;
    int gpio_data;
};

struct SpeakerConfig {
    SpeakerType type;
    union {
        SpeakerPDMConfig pdm;
        SpeakerI2SConfig i2s;
    };
    float volume;
    int sampleRate;
    int nb_providers;
};

enum class MicrophoneType {
    MICROPHONE_I2S,
    MICROPHONE_PDM,
    MICROPHONE_NONE
};

struct MicrophonePDMConfig {
    int gpio_clk;
    int gpio_data;
};

struct MicrophoneI2SConfig {
    int gpio_clk;
    int gpio_ws;
    int gpio_data;
};

struct MicrophoneConfig {
    MicrophoneType type;
    union {
        MicrophonePDMConfig pdm;
        MicrophoneI2SConfig i2s;
    };
    int32_t gain;
    uint32_t sampleRate;
};

struct AudioConfig {
    SpeakerConfig speaker;
    MicrophoneConfig microphone;
};

struct CameraGpioConfig {
    int pin_pwdn;
    int pin_reset;
    int pin_xclk;
    int pin_sccb_sda;
    int pin_sccb_scl;

    int pin_d7;
    int pin_d6;
    int pin_d5;
    int pin_d4;
    int pin_d3;
    int pin_d2;
    int pin_d1;
    int pin_d0;

    int pin_vsync;
    int pin_href;
    int pin_pclk;
};

struct CameraConfig {
    CameraGpioConfig gpio;
    int xclk_freq_hz;
    bool vflip;
    bool hmirror;
    uint16_t server_port;
};

enum class ScreenType {
    SCREEN_NONE,
    SCREEN_SH1106,
    SCREEN_SSD1309,
};

struct ScreenConfig {
    ScreenType type;
    float refresh_rate;
    uint32_t i2c_clock_speed; // I2C SCL clock speed in Hz
};

struct ButtonsConfig {
    int gpio_left;
    int gpio_right;
    int polling_interval_ms;
    int long_press_duration_ms;
};

struct AnalogConfig {
    int gpio_select_1;
    int gpio_select_2;
    int gpio_select_3;
    int gpio_select_4;
    int channel;
    float ema_alpha;
};

enum class IMUType {
    IMU_NONE,
    IMU_MPU6050,
    IMU_LSM6DS3
};

struct IMUConfig {
    IMUType type;
    int i2c_address;
    int i2c_clock_speed;
};

struct MotorDriverConfig
{
    uint32_t i2c_clock_speed; // I2C SCL clock speed in Hz
};

struct PowerDriverConfig
{
    uint32_t i2c_clock_speed; // I2C SCL clock speed in Hz
};

struct KinematicsConfig {
    float leg_thigh_length;
    float leg_calf_length;
    float hip_offset;
    float hip_pos_x;
    float hip_pos_y;
};

struct WiFiConfig {
    uint8_t max_retries;
    const char* ap_ssid;
    const char* ap_password;
};

/** <API_REF>
 * @type JointConfig
 * @desc Configuration for a single joint.
 * @field motor_driver_index int32 Channel index of the motor on the motor driver.
 * @field analog_reader_index int32 Channel index of the motor feedback on the analog reader.
 * @field min_angle_rad float32 Minimum angle of the joint in radians.
 * @field max_angle_rad float32 Maximum angle of the joint in radians.
 * @field is_inverted bool Flag indicating whether the joint is inverted or not.
 * @field has_feedback bool Flag indicating whether the joint has feedback or not.
 * @field has_mechanical_stops bool Flag indicating whether the joint has mechanical stops or not.
 * @field min_stop_rad float32 Minimum angle of the joint's mechanical stop in radians.
 * @field max_stop_rad float32 Maximum angle of the joint's mechanical stop in radians.
 * @field max_velocity_rad_s float32 Maximum velocity of the joint in radians per second.
 * @field max_acceleration_rad_s2 float32 Maximum acceleration of the joint in radians per second squared.
 */
struct JointConfig {
    int motor_driver_index;
    int analog_reader_index;
    float min_angle_rad;
    float max_angle_rad;
    bool is_inverted;
    bool has_feedback;
    bool has_mechanical_stops;
    float min_stop_rad;
    float max_stop_rad;
    float max_velocity_rad_s;
    float max_acceleration_rad_s2;
};

struct LegConfig {
    JointConfig hip_roll;
    JointConfig hip_pitch;
    JointConfig knee_pitch;
    int contact_sensor_index;
    bool has_y_inverted;
};

struct BodyConfig {
    JointConfig ear_r;
    JointConfig ear_l;
    LegConfig leg_fl;
    LegConfig leg_bl;
    LegConfig leg_br;
    LegConfig leg_fr;
};

struct RobotConfig {
    I2CConfig i2c;
    AudioConfig audio;
    CameraConfig camera;
    ScreenConfig screen;
    ButtonsConfig buttons;
    AnalogConfig analog;
    IMUConfig imu;
    MotorDriverConfig motor_driver;
    PowerDriverConfig power_driver;
    KinematicsConfig kinematics;
    BodyConfig body;
    WiFiConfig wifi;

    ////////////
    // Helper functions to load/save the config from/to JSON
    ////////////

    /**
     * @brief Load the configuration from a JSON input stream.
     * @param inputStream The input stream containing the JSON data.
     */
    void loadFromStream(std::istream &inputStream);

    /**
     * @brief Load the configuration from a JSON string.
     * @param jsonString The JSON string containing the configuration data.
     */
    void loadFromString(const char* jsonString);

    /**
     * @brief Save the configuration to a buffer as a JSON string.
     * @param outputBuffer The buffer to store the JSON string.
     * @param maxLen The maximum length of the output buffer.
     * @return The number of bytes written to the buffer.
     */
    size_t saveToBuffer(char* outputBuffer, size_t maxLen);

    /**
     * @brief Save the configuration to a JSON output stream.
     * @param outputStream The output stream to write the JSON data.
     * @return True if the operation was successful, false otherwise.
     */
    bool saveToStream(std::ostream &outputStream);
};

extern RobotConfig config;
