#include "settings/Settings.hpp"
#include "settings/Settings.Error.hpp"
#include "common/Log.hpp"

constexpr static const char* TAG = "Settings";


////////////
// Serialization and deserialization functions (for ArduinoJson)
////////////


/// I2CBusConfig
inline void convertToJson(const I2CBusConfig& src, JsonVariant& dst)
{
    dst["gpio_sda"] = src.gpio_sda;
    dst["gpio_scl"] = src.gpio_scl;
}
inline void convertFromJson(JsonVariantConst src, I2CBusConfig& dst) {
    dst.gpio_sda = src["gpio_sda"] | dst.gpio_sda;
    dst.gpio_scl = src["gpio_scl"] | dst.gpio_scl;
}
inline bool canConvertFromJson(JsonVariantConst src, I2CBusConfig& dst) { return src.is<JsonObjectConst>(); }

/// I2CConfig
inline void convertToJson(const I2CConfig& src, JsonVariant& dst)
{
    dst["primary"] = src.primary;
    dst["secondary"] = src.secondary;
}
inline void convertFromJson(JsonVariantConst src, I2CConfig& dst) {
    if (src["primary"].is<JsonObjectConst>()) convertFromJson(src["primary"], dst.primary);
    if (src["secondary"].is<JsonObjectConst>()) convertFromJson(src["secondary"], dst.secondary);
}
inline bool canConvertFromJson(JsonVariantConst src, I2CConfig& dst) { return src.is<JsonObjectConst>(); }

/// SpeakerPDMConfig
inline void convertToJson(const SpeakerPDMConfig& src, JsonVariant& dst)
{
    dst["gpio_out"] = src.gpio_out;
}
inline void convertFromJson(JsonVariantConst src, SpeakerPDMConfig& dst) {
    dst.gpio_out = src["gpio_out"] | dst.gpio_out;
}
inline bool canConvertFromJson(JsonVariantConst src, SpeakerPDMConfig& dst) { return src.is<JsonObjectConst>(); }

/// SpeakerI2SConfig
inline void convertToJson(const SpeakerI2SConfig& src, JsonVariant& dst)
{
    dst["gpio_clk"] = src.gpio_clk;
    dst["gpio_ws"] = src.gpio_ws;
    dst["gpio_data"] = src.gpio_data;
}
inline void convertFromJson(JsonVariantConst src, SpeakerI2SConfig& dst) {
    dst.gpio_clk = src["gpio_clk"] | dst.gpio_clk;
    dst.gpio_ws = src["gpio_ws"] | dst.gpio_ws;
    dst.gpio_data = src["gpio_data"] | dst.gpio_data;
}
inline bool canConvertFromJson(JsonVariantConst src, SpeakerI2SConfig& dst) { return src.is<JsonObjectConst>(); }

// SpeakerConfig
inline void convertToJson(const SpeakerConfig& src, JsonVariant& dst)
{
    if (src.type == SpeakerType::SPEAKER_PDM) { dst["type"] = "PDM"; }
    else if (src.type == SpeakerType::SPEAKER_I2S) { dst["type"] = "I2S"; }
    else { dst["type"] = "NONE"; }

    if (src.type == SpeakerType::SPEAKER_PDM) { dst["pdm"] = src.pdm; }
    else if (src.type == SpeakerType::SPEAKER_I2S) { dst["i2s"] = src.i2s; }

    dst["volume"] = src.volume;
    dst["sampleRate"] = src.sampleRate;
    dst["nb_providers"] = src.nb_providers;
}
inline void convertFromJson(JsonVariantConst src, SpeakerConfig& dst)
{
    std::string speakerTypeStr = src["type"] | "NONE";
    if (speakerTypeStr == "PDM") {
        dst.type = SpeakerType::SPEAKER_PDM;
        if (src["pdm"].is<JsonObjectConst>()) convertFromJson(src["pdm"], dst.pdm);
    } else if (speakerTypeStr == "I2S") {
        dst.type = SpeakerType::SPEAKER_I2S;
        if (src["i2s"].is<JsonObjectConst>()) convertFromJson(src["i2s"], dst.i2s);
    } else {
        dst.type = SpeakerType::SPEAKER_NONE;
    }
    dst.nb_providers = src["nb_providers"] | dst.nb_providers;
}
inline bool canConvertFromJson(JsonVariantConst src, SpeakerConfig& dst) { return src.is<JsonObjectConst>(); }

/// MicrophonePDMConfig
inline void convertToJson(const MicrophonePDMConfig& src, JsonVariant& dst)
{
    dst["gpio_clk"] = src.gpio_clk;
    dst["gpio_data"] = src.gpio_data;
}
inline void convertFromJson(JsonVariantConst src, MicrophonePDMConfig& dst) {
    dst.gpio_clk = src["gpio_clk"] | dst.gpio_clk;
    dst.gpio_data = src["gpio_data"] | dst.gpio_data;
}
inline bool canConvertFromJson(JsonVariantConst src, MicrophonePDMConfig& dst) { return src.is<JsonObjectConst>(); }

/// MicrophoneI2SConfig
inline void convertToJson(const MicrophoneI2SConfig& src, JsonVariant& dst)
{
    dst["gpio_clk"] = src.gpio_clk;
    dst["gpio_ws"] = src.gpio_ws;
    dst["gpio_data"] = src.gpio_data;
}
inline void convertFromJson(JsonVariantConst src, MicrophoneI2SConfig& dst) {
    dst.gpio_clk = src["gpio_clk"] | dst.gpio_clk;
    dst.gpio_ws = src["gpio_ws"] | dst.gpio_ws;
    dst.gpio_data = src["gpio_data"] | dst.gpio_data;
}
inline bool canConvertFromJson(JsonVariantConst src, MicrophoneI2SConfig& dst) { return src.is<JsonObjectConst>(); }

// MicrophoneConfig
inline void convertToJson(const MicrophoneConfig& src, JsonVariant& dst)
{
    if (src.type == MicrophoneType::MICROPHONE_PDM) { dst["type"] = "PDM"; }
    else if (src.type == MicrophoneType::MICROPHONE_I2S) { dst["type"] = "I2S"; }
    else { dst["type"] = "NONE"; }

    if (src.type == MicrophoneType::MICROPHONE_PDM) { dst["pdm"] = src.pdm; }
    else if (src.type == MicrophoneType::MICROPHONE_I2S) { dst["i2s"] = src.i2s; }

    dst["gain"] = src.gain;
    dst["sampleRate"] = src.sampleRate;
}
inline void convertFromJson(JsonVariantConst src, MicrophoneConfig& dst)
{
    std::string microphoneTypeStr = src["type"] | "NONE";
    if (microphoneTypeStr == "PDM") {
        dst.type = MicrophoneType::MICROPHONE_PDM;
        if (src["pdm"].is<JsonObjectConst>()) convertFromJson(src["pdm"], dst.pdm);
    } else if (microphoneTypeStr == "I2S") {
        dst.type = MicrophoneType::MICROPHONE_I2S;
        if (src["i2s"].is<JsonObjectConst>()) convertFromJson(src["i2s"], dst.i2s);
    } else {
        dst.type = MicrophoneType::MICROPHONE_NONE;
    }
    dst.gain = src["gain"] | dst.gain;
    dst.sampleRate = src["sampleRate"] | dst.sampleRate;
}
inline bool canConvertFromJson(JsonVariantConst src, MicrophoneConfig& dst) { return src.is<JsonObjectConst>(); }

/// AudioConfig
inline void convertToJson(const AudioConfig& src, JsonVariant& dst)
{
    dst["speaker"] = src.speaker;
    dst["microphone"] = src.microphone;
}
inline void convertFromJson(JsonVariantConst src, AudioConfig& dst)
{
    if (src["speaker"].is<JsonObjectConst>()) convertFromJson(src["speaker"], dst.speaker);
    if (src["microphone"].is<JsonObjectConst>()) convertFromJson(src["microphone"], dst.microphone);
}
inline bool canConvertFromJson(JsonVariantConst src, AudioConfig& dst) { return src.is<JsonObjectConst>(); }

/// CameraGpioConfig
inline void convertToJson(const CameraGpioConfig& src, JsonVariant& dst)
{
    dst["pin_pwdn"] = src.pin_pwdn;
    dst["pin_reset"] = src.pin_reset;
    dst["pin_xclk"] = src.pin_xclk;
    dst["pin_sccb_sda"] = src.pin_sccb_sda;
    dst["pin_sccb_scl"] = src.pin_sccb_scl;

    dst["pin_d7"] = src.pin_d7;
    dst["pin_d6"] = src.pin_d6;
    dst["pin_d5"] = src.pin_d5;
    dst["pin_d4"] = src.pin_d4;
    dst["pin_d3"] = src.pin_d3;
    dst["pin_d2"] = src.pin_d2;
    dst["pin_d1"] = src.pin_d1;
    dst["pin_d0"] = src.pin_d0;

    dst["pin_vsync"] = src.pin_vsync;
    dst["pin_href"] = src.pin_href;
    dst["pin_pclk"] = src.pin_pclk;
}
inline void convertFromJson(JsonVariantConst src, CameraGpioConfig& dst)
{
    dst.pin_pwdn = src["pin_pwdn"] | dst.pin_pwdn;
    dst.pin_reset = src["pin_reset"] | dst.pin_reset;
    dst.pin_xclk = src["pin_xclk"] | dst.pin_xclk;
    dst.pin_sccb_sda = src["pin_sccb_sda"] | dst.pin_sccb_sda;
    dst.pin_sccb_scl = src["pin_sccb_scl"] | dst.pin_sccb_scl;

    dst.pin_d7 = src["pin_d7"] | dst.pin_d7;
    dst.pin_d6 = src["pin_d6"] | dst.pin_d6;
    dst.pin_d5 = src["pin_d5"] | dst.pin_d5;
    dst.pin_d4 = src["pin_d4"] | dst.pin_d4;
    dst.pin_d3 = src["pin_d3"] | dst.pin_d3;
    dst.pin_d2 = src["pin_d2"] | dst.pin_d2;
    dst.pin_d1 = src["pin_d1"] | dst.pin_d1;
    dst.pin_d0 = src["pin_d0"] | dst.pin_d0;

    dst.pin_vsync = src["pin_vsync"] | dst.pin_vsync;
    dst.pin_href = src["pin_href"] | dst.pin_href;
    dst.pin_pclk = src["pin_pclk"] | dst.pin_pclk;
}
inline bool canConvertFromJson(JsonVariantConst src, CameraGpioConfig& dst) { return src.is<JsonObjectConst>(); }

// CameraConfig
inline void convertToJson(const CameraConfig& src, JsonVariant& dst)
{
    dst["gpio"] = src.gpio;
    dst["xclk_freq_hz"] = src.xclk_freq_hz;
    dst["vflip"] = src.vflip;
    dst["hmirror"] = src.hmirror;
    dst["server_port"] = src.server_port;
}
inline void convertFromJson(JsonVariantConst src, CameraConfig& dst)
{
    if (src["gpio"].is<JsonObjectConst>()) convertFromJson(src["gpio"], dst.gpio);
    dst.xclk_freq_hz = src["xclk_freq_hz"] | dst.xclk_freq_hz;
    dst.vflip = src["vflip"] | dst.vflip;
    dst.hmirror = src["hmirror"] | dst.hmirror;
    dst.server_port = src["server_port"] | dst.server_port;
}
inline bool canConvertFromJson(JsonVariantConst src, CameraConfig& dst) { return src.is<JsonObjectConst>(); }

/// ScreenConfig
inline void convertToJson(const ScreenConfig& src, JsonVariant& dst)
{
    if (src.type == ScreenType::SCREEN_SH1106) { dst["type"] = "SH1106"; }
    else if (src.type == ScreenType::SCREEN_SSD1309) { dst["type"] = "SSD1309"; }
    else { dst["type"] = "NONE"; }
    dst["refresh_rate"] = src.refresh_rate;
    dst["i2c_clock_speed"] = src.i2c_clock_speed;
}
inline void convertFromJson(JsonVariantConst src, ScreenConfig& dst)
{
    std::string screenTypeStr = src["type"] | "NONE";
    if (screenTypeStr == "SH1106") { dst.type = ScreenType::SCREEN_SH1106; }
    else if (screenTypeStr == "SSD1309") { dst.type = ScreenType::SCREEN_SSD1309; }
    else { dst.type = ScreenType::SCREEN_NONE; }
    dst.refresh_rate = src["refresh_rate"] | dst.refresh_rate;
    dst.i2c_clock_speed = src["i2c_clock_speed"] | dst.i2c_clock_speed;
}
inline bool canConvertFromJson(JsonVariantConst src, ScreenConfig& dst) { return src.is<JsonObjectConst>(); }

/// ButtonsConfig
inline void convertToJson(const ButtonsConfig& src, JsonVariant& dst)
{
    dst["gpio_left"] = src.gpio_left;
    dst["gpio_right"] = src.gpio_right;
    dst["polling_interval_ms"] = src.polling_interval_ms;
    dst["long_press_duration_ms"] = src.long_press_duration_ms;
}
inline void convertFromJson(JsonVariantConst src, ButtonsConfig& dst) {
    dst.gpio_left = src["gpio_left"] | dst.gpio_left;
    dst.gpio_right = src["gpio_right"] | dst.gpio_right;
    dst.polling_interval_ms = src["polling_interval_ms"] | dst.polling_interval_ms;
    dst.long_press_duration_ms = src["long_press_duration_ms"] | dst.long_press_duration_ms;
}
inline bool canConvertFromJson(JsonVariantConst src, ButtonsConfig& dst) { return src.is<JsonObjectConst>(); }

/// AnalogConfig
inline void convertToJson(const AnalogConfig& src, JsonVariant& dst)
{
    dst["gpio_select_1"] = src.gpio_select_1;
    dst["gpio_select_2"] = src.gpio_select_2;
    dst["gpio_select_3"] = src.gpio_select_3;
    dst["gpio_select_4"] = src.gpio_select_4;
    dst["channel"] = src.channel;
    dst["ema_alpha"] = src.ema_alpha;
}
inline void convertFromJson(JsonVariantConst src, AnalogConfig& dst) {
    dst.gpio_select_1 = src["gpio_select_1"] | dst.gpio_select_1;
    dst.gpio_select_2 = src["gpio_select_2"] | dst.gpio_select_2;
    dst.gpio_select_3 = src["gpio_select_3"] | dst.gpio_select_3;
    dst.gpio_select_4 = src["gpio_select_4"] | dst.gpio_select_4;
    dst.channel = src["channel"] | dst.channel;
    dst.ema_alpha = src["ema_alpha"] | dst.ema_alpha;
}
inline bool canConvertFromJson(JsonVariantConst src, AnalogConfig& dst) { return src.is<JsonObjectConst>(); }

/// IMUConfig
inline void convertToJson(const IMUConfig& src, JsonVariant& dst)
{
    if (src.type == IMUType::IMU_MPU6050) { dst["type"] = "MPU6050"; }
    else if (src.type == IMUType::IMU_LSM6DS3) { dst["type"] = "LSM6DS3"; }
    else { dst["type"] = "NONE"; }
    dst["i2c_address"] = src.i2c_address;
    dst["i2c_clock_speed"] = src.i2c_clock_speed;
}
inline void convertFromJson(JsonVariantConst src, IMUConfig& dst)
{
    std::string imuTypeStr = src["type"] | "NONE";
    if (imuTypeStr == "MPU6050") { dst.type = IMUType::IMU_MPU6050; }
    else if (imuTypeStr == "LSM6DS3") { dst.type = IMUType::IMU_LSM6DS3; }
    else { dst.type = IMUType::IMU_NONE; }
    dst.i2c_address = src["i2c_address"] | dst.i2c_address;
    dst.i2c_clock_speed = src["i2c_clock_speed"] | dst.i2c_clock_speed;
}
inline bool canConvertFromJson(JsonVariantConst src, IMUConfig& dst) { return src.is<JsonObjectConst>(); }

/// MotorDriverConfig
inline void convertToJson(const MotorDriverConfig& src, JsonVariant& dst)
{
    dst["i2c_clock_speed"] = src.i2c_clock_speed;
}
inline void convertFromJson(JsonVariantConst src, MotorDriverConfig& dst)
{
    dst.i2c_clock_speed = src["i2c_clock_speed"] | dst.i2c_clock_speed;
}
inline bool canConvertFromJson(JsonVariantConst src, MotorDriverConfig& dst) { return src.is<JsonObjectConst>(); }

/// PowerDriverConfig
inline void convertToJson(const PowerDriverConfig& src, JsonVariant& dst)
{
    dst["i2c_clock_speed"] = src.i2c_clock_speed;
}
inline void convertFromJson(JsonVariantConst src, PowerDriverConfig& dst)
{
    dst.i2c_clock_speed = src["i2c_clock_speed"] | dst.i2c_clock_speed;
}
inline bool canConvertFromJson(JsonVariantConst src, PowerDriverConfig& dst) { return src.is<JsonObjectConst>(); }

/// KinematicsConfig
inline void convertToJson(const KinematicsConfig& src, JsonVariant& dst)
{
    dst["leg_thigh_length"] = src.leg_thigh_length;
    dst["leg_calf_length"] = src.leg_calf_length;
    dst["hip_offset"] = src.hip_offset;
    dst["hip_pos_x"] = src.hip_pos_x;
    dst["hip_pos_y"] = src.hip_pos_y;
}
inline void convertFromJson(JsonVariantConst src, KinematicsConfig& dst)
{
    dst.leg_thigh_length = src["leg_thigh_length"] | dst.leg_thigh_length;
    dst.leg_calf_length = src["leg_calf_length"] | dst.leg_calf_length;
    dst.hip_offset = src["hip_offset"] | dst.hip_offset;
    dst.hip_pos_x = src["hip_pos_x"] | dst.hip_pos_x;
    dst.hip_pos_y = src["hip_pos_y"] | dst.hip_pos_y;
}
inline bool canConvertFromJson(JsonVariantConst src, KinematicsConfig& dst) { return src.is<JsonObjectConst>(); }

/// JointConfig
inline void convertToJson(const JointConfig& src, JsonVariant& dst)
{
    dst["motor_driver_index"] = src.motor_driver_index;
    dst["analog_reader_index"] = src.analog_reader_index;
    dst["min_angle_rad"] = src.min_angle_rad;
    dst["max_angle_rad"] = src.max_angle_rad;
    dst["is_inverted"] = src.is_inverted;
    dst["has_feedback"] = src.has_feedback;
    dst["has_mechanical_stops"] = src.has_mechanical_stops;
}
inline void convertFromJson(JsonVariantConst src, JointConfig& dst)
{
    dst.motor_driver_index = src["motor_driver_index"] | dst.motor_driver_index;
    dst.analog_reader_index = src["analog_reader_index"] | dst.analog_reader_index;
    dst.min_angle_rad = src["min_angle_rad"] | dst.min_angle_rad;
    dst.max_angle_rad = src["max_angle_rad"] | dst.max_angle_rad;
    dst.is_inverted = src["is_inverted"] | dst.is_inverted;
    dst.has_feedback = src["has_feedback"] | dst.has_feedback;
    dst.has_mechanical_stops = src["has_mechanical_stops"] | dst.has_mechanical_stops;
}
inline bool canConvertFromJson(JsonVariantConst src, JointConfig& dst) { return src.is<JsonObjectConst>(); }

/// LegConfig
inline void convertToJson(const LegConfig& src, JsonVariant& dst)
{
    dst["hip_roll"] = src.hip_roll;
    dst["hip_pitch"] = src.hip_pitch;
    dst["knee_pitch"] = src.knee_pitch;
    dst["contact_sensor_index"] = src.contact_sensor_index;
    dst["has_y_inverted"] = src.has_y_inverted;
}
inline void convertFromJson(JsonVariantConst src, LegConfig& dst)
{
    if (src["hip_roll"].is<JsonObjectConst>()) convertFromJson(src["hip_roll"], dst.hip_roll);
    if (src["hip_pitch"].is<JsonObjectConst>()) convertFromJson(src["hip_pitch"], dst.hip_pitch);
    if (src["knee_pitch"].is<JsonObjectConst>()) convertFromJson(src["knee_pitch"], dst.knee_pitch);
    dst.contact_sensor_index = src["contact_sensor_index"] | dst.contact_sensor_index;
    dst.has_y_inverted = src["has_y_inverted"] | dst.has_y_inverted;
}
inline bool canConvertFromJson(JsonVariantConst src, LegConfig& dst) { return src.is<JsonObjectConst>(); }

/// BodyConfig
inline void convertToJson(const BodyConfig& src, JsonVariant& dst)
{
    dst["ear_r"] = src.ear_r;
    dst["ear_l"] = src.ear_l;
    dst["leg_fl"] = src.leg_fl;
    dst["leg_bl"] = src.leg_bl;
    dst["leg_br"] = src.leg_br;
    dst["leg_fr"] = src.leg_fr;
}
inline void convertFromJson(JsonVariantConst src, BodyConfig& dst)
{
    if (src["ear_r"].is<JsonObjectConst>()) convertFromJson(src["ear_r"], dst.ear_r);
    if (src["ear_l"].is<JsonObjectConst>()) convertFromJson(src["ear_l"], dst.ear_l);
    if (src["leg_fl"].is<JsonObjectConst>()) convertFromJson(src["leg_fl"], dst.leg_fl);
    if (src["leg_bl"].is<JsonObjectConst>()) convertFromJson(src["leg_bl"], dst.leg_bl);
    if (src["leg_br"].is<JsonObjectConst>()) convertFromJson(src["leg_br"], dst.leg_br);
    if (src["leg_fr"].is<JsonObjectConst>()) convertFromJson(src["leg_fr"], dst.leg_fr);
}
inline bool canConvertFromJson(JsonVariantConst src, BodyConfig& dst) { return src.is<JsonObjectConst>(); }

/// WiFiConfig
inline void convertToJson(const WiFiConfig& src, JsonVariant& dst)
{
    dst["max_retries"] = src.max_retries;
    dst["ap_ssid"] = src.ap_ssid;
    dst["ap_password"] = src.ap_password;
}
inline void convertFromJson(JsonVariantConst src, WiFiConfig& dst) {
    dst.max_retries = src["max_retries"] | dst.max_retries;
    dst.ap_ssid = src["ap_ssid"] | dst.ap_ssid;
    dst.ap_password = src["ap_password"] | dst.ap_password;
}
inline bool canConvertFromJson(JsonVariantConst src, WiFiConfig& dst) { return src.is<JsonObjectConst>(); }

/// RobotConfig
inline void convertToJson(const RobotConfig& src, JsonVariant& dst)
{
    dst["i2c"] = src.i2c;
    dst["audio"] = src.audio;
    dst["camera"] = src.camera;
    dst["screen"] = src.screen;
    dst["buttons"] = src.buttons;
    dst["analog"] = src.analog;
    dst["imu"] = src.imu;
    dst["motor_driver"] = src.motor_driver;
    dst["power_driver"] = src.power_driver;
    dst["kinematics"] = src.kinematics;
    dst["body"] = src.body;
    dst["wifi"] = src.wifi;
}
inline void convertFromJson(JsonVariantConst src, RobotConfig& dst) {
    if (src["i2c"].is<JsonObjectConst>()) convertFromJson(src["i2c"], dst.i2c);
    if (src["audio"].is<JsonObjectConst>()) convertFromJson(src["audio"], dst.audio);
    if (src["camera"].is<JsonObjectConst>()) convertFromJson(src["camera"], dst.camera);
    if (src["screen"].is<JsonObjectConst>()) convertFromJson(src["screen"], dst.screen);
    if (src["buttons"].is<JsonObjectConst>()) convertFromJson(src["buttons"], dst.buttons);
    if (src["analog"].is<JsonObjectConst>()) convertFromJson(src["analog"], dst.analog);
    if (src["imu"].is<JsonObjectConst>()) convertFromJson(src["imu"], dst.imu);
    if (src["motor_driver"].is<JsonObjectConst>()) convertFromJson(src["motor_driver"], dst.motor_driver);
    if (src["power_driver"].is<JsonObjectConst>()) convertFromJson(src["power_driver"], dst.power_driver);
    if (src["kinematics"].is<JsonObjectConst>()) convertFromJson(src["kinematics"], dst.kinematics);
    if (src["body"].is<JsonObjectConst>()) convertFromJson(src["body"], dst.body);
    if (src["wifi"].is<JsonObjectConst>()) convertFromJson(src["wifi"], dst.wifi);
}
inline bool canConvertFromJson(JsonVariantConst src, RobotConfig& dst) { return src.is<JsonObjectConst>(); }


////////////
// Helper functions
////////////


void RobotConfig::loadFromStream(std::istream &inputStream)
{
    JsonDocument doc;
    if (deserializeJson(doc, inputStream) == DeserializationError::Ok)
    {
        convertFromJson(doc.as<JsonVariantConst>(), *this);
    }
    else
    {
        LOG_ERROR(TAG, "Failed to deserialize JSON from stream");
        Error::RegisterErrorEvent(SettingsErrors::ErrorEventStreamDeserializeFailed());
    }
}

void RobotConfig::loadFromString(const char* jsonString)
{
    JsonDocument doc;
    if (deserializeJson(doc, jsonString) == DeserializationError::Ok)
    {
        convertFromJson(doc.as<JsonVariantConst>(), *this);
    }
    else
    {
        LOG_ERROR(TAG, "Failed to deserialize JSON from string");
        Error::RegisterErrorEvent(SettingsErrors::ErrorEventStringDeserializeFailed());
    }
}

size_t RobotConfig::saveToBuffer(char* outputBuffer, size_t maxLen)
{
    JsonDocument doc;
    doc.set(*this);

    return serializeJsonPretty(doc, outputBuffer, maxLen);
}

bool RobotConfig::saveToStream(std::ostream &outputStream)
{
    JsonDocument doc;
    doc.set(*this);

    size_t bytesWritten = serializeJsonPretty(doc, outputStream);
    return bytesWritten > 0;
}