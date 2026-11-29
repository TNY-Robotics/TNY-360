#pragma once
#include "common/utils.hpp"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace IPC
{
    /**
     * @brief Thread-safe data wrapper using FreeRTOS queues.
     * @tparam T The type of data to be stored in the thread-safe wrapper.
     */
    template<typename T>
    class ThreadSafeData
    {
    public:
        ThreadSafeData() = default;
        ~ThreadSafeData() = default;

        /**
         * @brief Initialize the thread-safe data wrapper.
         * @return Status::Ok if successful, Status::Failure otherwise.
         */
        Status init()
        {
            data_queue = xQueueCreateStatic(1, sizeof(T), queue_buffer, &queue_struct);
            if (data_queue == nullptr)
            {
                return Status::Failure;
            }
            return Status::Ok;
        }

        /**
         * @brief Deinitialize the thread-safe data wrapper.
         * @return Status::Ok if successful, Status::Failure otherwise.
         */
        Status deinit()
        {
            if (data_queue != nullptr)
            {
                vQueueDelete(data_queue);
                data_queue = nullptr;
            }
            return Status::Ok;
        }

        /**
         * @brief Set the value of the thread-safe data.
         * @param value The value to be set.
         * @return Status::Ok if successful, Status::Failure otherwise.
         */
        Status set(const T& value)
        {
            if (xQueueOverwrite(data_queue, &value) != pdPASS)
            {
                return Status::Failure;
            }
            return Status::Ok;
        }

        /**
         * @brief Get the value of the thread-safe data.
         * @param value A pointer to the value to be retrieved.
         * @return true if successful, false otherwise.
         */
        bool get(T* value)
        {
            return (xQueueReceive(data_queue, value, 0) == pdTRUE);
        }
    private:
        /// @brief The buffer for the FreeRTOS queue.
        DRAM_ATTR static uint8_t queue_buffer[sizeof(T)];
        /// @brief The static structure for the FreeRTOS queue.
        DRAM_ATTR static StaticQueue_t queue_struct;
        /// @brief The handle for the FreeRTOS queue.
        QueueHandle_t data_queue;
    };
}