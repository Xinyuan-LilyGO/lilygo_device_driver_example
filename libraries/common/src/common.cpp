/*
 * @Description: None
 */
#include "common.h"

#if defined(CONFIG_ESP_HOSTED_SDIO_HOST_INTERFACE)
#include "esp_err.h"
#include "esp_hosted_transport_config.h"

namespace {

esp_err_t WifiCoprocessorResetCallback(void*, bool level) {
  return common::SetWifiCoprocessorResetLevel(level) ? ESP_OK : ESP_FAIL;
}

}  // namespace
#endif

namespace common {

bool RegisterWifiCoprocessorResetCallback() {
#if defined(CONFIG_ESP_HOSTED_SDIO_HOST_INTERFACE)
  return esp_hosted_sdio_set_reset_callback(
             WifiCoprocessorResetCallback, nullptr) == ESP_TRANSPORT_OK;
#else
  return false;
#endif
}

}  // namespace common
