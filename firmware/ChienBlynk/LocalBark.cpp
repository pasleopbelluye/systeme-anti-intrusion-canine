#include "LocalBark.h"

#include <Arduino.h>
#include <atomic>
#include <driver/dac_continuous.h>

#include "BarkSample.h"

namespace {
constexpr uint32_t DMA_DESCRIPTOR_COUNT = 6;
constexpr size_t DMA_BUFFER_SIZE = 512;
constexpr uint32_t DMA_DRAIN_MS =
    (DMA_DESCRIPTOR_COUNT * DMA_BUFFER_SIZE * 1000 + BARK_SAMPLE_RATE - 1) /
    BARK_SAMPLE_RATE + 20;

std::atomic<bool> playing{false};

void playTask(void *) {
  dac_continuous_config_t config{};
  config.chan_mask = DAC_CHANNEL_MASK_CH0;  // GPIO25 on the ESP32.
  config.desc_num = DMA_DESCRIPTOR_COUNT;
  config.buf_size = DMA_BUFFER_SIZE;
  config.freq_hz = BARK_SAMPLE_RATE;
  config.clk_src = DAC_DIGI_CLK_SRC_DEFAULT;
  config.chan_mode = DAC_CHANNEL_MODE_SIMUL;

  dac_continuous_handle_t dac = nullptr;
  esp_err_t result = dac_continuous_new_channels(&config, &dac);
  size_t loaded = 0;
  if (result == ESP_OK) {
    result = dac_continuous_enable(dac);
    if (result == ESP_OK) {
      Serial.println("Aboiement interne : lecture sur GPIO25.");
      // The driver copies the read-only samples into its DMA buffers.
      result = dac_continuous_write(dac, const_cast<uint8_t *>(BARK_SAMPLES),
                                    sizeof(BARK_SAMPLES), &loaded, 1000);
      if (result == ESP_OK) vTaskDelay(pdMS_TO_TICKS(DMA_DRAIN_MS));
      dac_continuous_disable(dac);
    }
    dac_continuous_del_channels(dac);
  }
  if (result == ESP_OK && loaded == sizeof(BARK_SAMPLES)) {
    Serial.println("Aboiement interne : lecture terminee.");
  } else {
    Serial.printf("Aboiement interne indisponible : %s (%u/%u echantillons).\n",
                  esp_err_to_name(result), unsigned(loaded), unsigned(sizeof(BARK_SAMPLES)));
  }
  playing = false;
  vTaskDelete(nullptr);
}
}  // namespace

void playLocalBark() {
  if (playing.exchange(true)) return;
  if (xTaskCreate(playTask, "Aboiement", 4096, nullptr, 2, nullptr) != pdPASS) {
    playing = false;
    Serial.println("Aboiement interne indisponible : memoire insuffisante.");
  }
}
