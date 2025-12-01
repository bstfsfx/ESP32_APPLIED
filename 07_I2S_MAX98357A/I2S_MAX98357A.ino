#include <Arduino.h>
#include "driver/i2s.h"

#define I2S_SAMPLE_RATE 44100  // Sample rate in Hz
#define I2S_BCK_PIN 26         // Bit Clock
#define I2S_WS_PIN 25          // Word Select (LRC)
#define I2S_DATA_PIN 22        // Data out

float volume = 0.5; // Adjust loudness (0.0 = mute, 1.0 = max)

const int noteFrequencies[] = {440, 523, 659, 784}; // A, C, E, G tones
const int noteDurationMs = 1000; // 1 second per tone
const int samplesPerNote = (I2S_SAMPLE_RATE * noteDurationMs) / 1000;

void setup() {
    Serial.begin(115200);

    // Configure I2S
    i2s_config_t i2s_config = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = I2S_SAMPLE_RATE,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_I2S,
        .intr_alloc_flags = 0,
        .dma_buf_count = 8,
        .dma_buf_len = 64,
        .use_apll = false,
        .tx_desc_auto_clear = true,
        .fixed_mclk = 0
    };

    // Assign pins
    i2s_pin_config_t pin_config = {
        .bck_io_num = I2S_BCK_PIN,
        .ws_io_num = I2S_WS_PIN,
        .data_out_num = I2S_DATA_PIN,
        .data_in_num = I2S_PIN_NO_CHANGE
    };

    // Initialize I2S
    i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pin_config);

    Serial.println("Playing musical tones: A, C, E, G...");
}

void loop() {
    uint16_t buffer[128];

    for (int n = 0; n < 4; n++) { // Loop through notes
        int freq = noteFrequencies[n];
        Serial.print("Playing note: "); Serial.println(freq);
        static uint16_t sample = 0;

        for (int s = 0; s < samplesPerNote; s += 128) {
            for (int i = 0; i < 128; i++) {
                buffer[i] = (sin(2.0 * M_PI * (sample++) / I2S_SAMPLE_RATE * freq) * 32767 * volume);
            }
            size_t bytes_written;
            i2s_write(I2S_NUM_0, buffer, sizeof(buffer), &bytes_written, portMAX_DELAY);
        }
    }
}
