#include "audio/SpeakerPDM.hpp"
#include "common/config.hpp"
#include "common/Log.hpp"
#include "common/Error.hpp"
#include "settings/Settings.hpp"
#include "audio/Speaker.Error.hpp"
#include <freertos/FreeRTOS.h>
#include <driver/i2s_pdm.h>
#include <vector>

Status SpeakerPDM::init()
{
    LOG_SCOPE(TAG, "SpeakerPDM::Init");

    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    chan_cfg.dma_desc_num = 8;    // Number of DMA buffers
    chan_cfg.dma_frame_num = 512; // Size of each buffer
    if (esp_err_t err = i2s_new_channel(&chan_cfg, &tx_handle, NULL); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to create I2S channel: %s", esp_err_to_name(err));
        Error::RegisterErrorEvent(SpeakerErrors::ErrorEventI2SChannelCreateFailed(err));
        return Status::Failure;
    }

    // Config PDM TX
    i2s_pdm_tx_config_t pdm_tx_cfg = {
        .clk_cfg = I2S_PDM_TX_CLK_DEFAULT_CONFIG(static_cast<uint32_t>(Settings::GetConfig().audio.speaker.sampleRate)),
        .slot_cfg = I2S_PDM_TX_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO),
        .gpio_cfg = {
            .clk = GPIO_NUM_NC, // No need
            .dout = static_cast<gpio_num_t>(Settings::GetConfig().audio.speaker.pdm.gpio_out), // Data sound out
            .dout2 = GPIO_NUM_NC, // No need
            .invert_flags = {
                .clk_inv = 0,
            },
        },
    };

    // Initialize PDM TX mode
    if (esp_err_t err = i2s_channel_init_pdm_tx_mode(tx_handle, &pdm_tx_cfg); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to init PDM TX mode: %s", esp_err_to_name(err));
        Error::RegisterErrorEvent(SpeakerErrors::ErrorEventModeInitFailed(err));
        return Status::Failure;
    }

    // Enable the channel
    if (esp_err_t err = i2s_channel_enable(tx_handle); err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to enable I2S channel: %s", esp_err_to_name(err));
        Error::RegisterErrorEvent(SpeakerErrors::ErrorEventChannelEnableFailed(err));
        return Status::Failure;
    }

    return Status::Ok;
}

Status SpeakerPDM::deinit()
{
    // Disable the channel
    if (tx_handle != nullptr)
    {
        if (esp_err_t err = i2s_channel_disable(tx_handle); err != ESP_OK)
        {
            LOG_ERROR(TAG, "Failed to disable I2S channel: %s", esp_err_to_name(err));
            Error::RegisterErrorEvent(SpeakerErrors::ErrorEventChannelDisableFailed(err));
            return Status::Failure;
        }

        // Delete the channel
        if (esp_err_t err = i2s_del_channel(tx_handle); err != ESP_OK)
        {
            LOG_ERROR(TAG, "Failed to delete I2S channel: %s", esp_err_to_name(err));
            Error::RegisterErrorEvent(SpeakerErrors::ErrorEventChannelDeleteFailed(err));
            return Status::Failure;
        }
        tx_handle = nullptr;
    }
    return Status::Ok;
}

void SpeakerPDM::writeSamples(const int16_t* samples, size_t sampleCount)
{
    if (tx_handle == NULL)
    {
        LOG_ERROR(TAG, "I2S channel not initialized");
        Error::RegisterErrorEvent(SpeakerErrors::ErrorEventChannelNotInitialized());
        return;
    }

    size_t bytesWritten = 0;
    size_t bytesToWrite = sampleCount * sizeof(int16_t);
    esp_err_t err = i2s_channel_write(tx_handle, (const void*)samples, bytesToWrite, &bytesWritten, portMAX_DELAY);
    if (err != ESP_OK)
    {
        LOG_ERROR(TAG, "Failed to write samples to I2S channel: %s", esp_err_to_name(err));
        Error::RegisterErrorEvent(SpeakerErrors::ErrorEventSampleWriteFailed(err));
    }
}