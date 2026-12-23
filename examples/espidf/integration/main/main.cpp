// Copyright (c) Johan Böhlin
// SPDX-License-Identifier: GPL-3.0-or-later

#include <Ieee802154NetworkShared.h>
#include <esp_err.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

extern "C" {
void app_main();
}

void app_main(void) {
  Ieee802154NetworkShared::MessageV1 message;
  Ieee802154NetworkShared::DiscoveryRequestV1 discovery_request;
  Ieee802154NetworkShared::DiscoveryResponseV1 discovery_response;
  Ieee802154NetworkShared::PendingTimestampResponseV1 pending_timestamp_response;
  Ieee802154NetworkShared::PendingPayloadResponseV1 pending_payload_response;
  Ieee802154NetworkShared::PendingFirmwareWifiCredentialsResponseV1 pending_firmware_wifi_credentials_response;
  Ieee802154NetworkShared::PendingFirmwareChecksumResponseV1 pending_firmware_checksum_response;
  Ieee802154NetworkShared::PendingFirmwareUrlResponseV1 pending_firmware_url_response;
  Ieee802154NetworkShared::ForgetHostResponseV1 forget_host_response;
  Ieee802154NetworkShared::PendingCompleteResponseV1 pending_complete_response;
  Ieee802154NetworkShared::PendingFirmwareOtaResponseV1 pending_firmware_ota_response;
  Ieee802154NetworkShared::FirmwareChunkRequestV1 firmware_chunk_request;
  Ieee802154NetworkShared::FirmwareChunkResponseV1 firmware_chunk_response;
  Ieee802154NetworkShared::FirmwareChunkUnavailableResponseV1 firmware_chunk_unavailable_response;
  Ieee802154NetworkShared::FirmwareOtaResultV1 firmware_ota_result;

  while (1) {
    vTaskDelay(500 / portTICK_PERIOD_MS);
    fflush(stdout);
  }
}
