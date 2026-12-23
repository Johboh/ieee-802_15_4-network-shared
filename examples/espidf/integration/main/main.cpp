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
  Ieee802154NetworkShared::DeviceInfoV1 device_info;
  Ieee802154NetworkShared::SendDeviceInfoResponseV1 send_device_info_response;

  // Write device info fields, and read them back.
  uint8_t fields[Ieee802154NetworkShared::DEVICE_INFO_MAX_FIELDS_SIZE];
  Ieee802154NetworkShared::DeviceInfoWriter writer(fields, sizeof(fields));
  writer.addUint(Ieee802154NetworkShared::DEVICE_INFO_TAG_FLASH_SIZE, 4 * 1024 * 1024);
  writer.addVersion(Ieee802154NetworkShared::DEVICE_INFO_TAG_IDF_VERSION, 5, 4, 3);
  writer.addString(Ieee802154NetworkShared::DEVICE_INFO_TAG_HARDWARE, "My board");

  Ieee802154NetworkShared::DeviceInfoReader reader(fields, writer.size());
  Ieee802154NetworkShared::DeviceInfoField field;
  while (reader.next(field)) {
    ESP_LOGI("example", "Device info field 0x%02x, %u bytes", field.tag, field.length);
  }

  while (1) {
    vTaskDelay(500 / portTICK_PERIOD_MS);
    fflush(stdout);
  }
}
