// Copyright (c) Johan Böhlin
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstdint>

// Handle all structures like protobuf, e.g. cannot remove fields and new fields should be added last.
namespace Ieee802154NetworkShared {

// This represents the maximum size of a message here, including the ID.
// Can be used to deduce available payload size of payloads.
// auto payload_size = MAX_MESSAGE_SIZE - sizeof(MessageV1);
constexpr uint8_t MAX_MESSAGE_SIZE = 79;

constexpr uint8_t MESSAGE_ID_MESSAGE = 0x03;

constexpr uint8_t MESSAGE_ID_DISCOVERY_REQUEST_V1 = 0x20;
constexpr uint8_t MESSAGE_ID_DISCOVERY_RESPONSE_V1 = 0x21;
// Can be sent at any point in time to tell host to forget its host and redo discovery.
constexpr uint8_t MESSAGE_ID_FORGET_HOST_RESPONSE_V1 = 0x22;

constexpr uint8_t MESSAGE_ID_PENDING_TIMESTAMP_RESPONSE_V1 = 0x30;
constexpr uint8_t MESSAGE_ID_PENDING_PAYLOAD_RESPONSE_V1 = 0x31;
// Sent by host after the last pending message. Nodes that don't know this message ignore it.
constexpr uint8_t MESSAGE_ID_PENDING_COMPLETE_RESPONSE_V1 = 0x32;

// Firmware update when using WiFi.
constexpr uint8_t MESSAGE_ID_PENDING_FIRMWARE_WIFI_CREDENTIALS_RESPONSE_V1 = 0x40;
constexpr uint8_t MESSAGE_ID_PENDING_FIRMWARE_CHECKSUM_RESPONSE_V1 = 0x41;
constexpr uint8_t MESSAGE_ID_PENDING_FIRMWARE_URL_RESPONSE_V1 = 0x42;

// Firmware update over 802.15.4, for nodes without WiFi. The node pulls the firmware from the host in chunks.
// 1. Host offers the firmware with PendingFirmwareOtaResponseV1 when the node asks for pending data.
// 2. Node asks for a few chunks at a time with FirmwareChunkRequestV1, and host answers with one
//    FirmwareChunkResponseV1 per chunk, or with FirmwareChunkUnavailableResponseV1.
// 3. Node reports the result with FirmwareOtaResultV1, and restarts on success.
constexpr uint8_t MESSAGE_ID_PENDING_FIRMWARE_OTA_RESPONSE_V1 = 0x60;
constexpr uint8_t MESSAGE_ID_FIRMWARE_CHUNK_REQUEST_V1 = 0x61;
constexpr uint8_t MESSAGE_ID_FIRMWARE_CHUNK_RESPONSE_V1 = 0x62;
constexpr uint8_t MESSAGE_ID_FIRMWARE_CHUNK_UNAVAILABLE_RESPONSE_V1 = 0x63;
constexpr uint8_t MESSAGE_ID_FIRMWARE_OTA_RESULT_V1 = 0x64;

/**
 * Regular payload message send by node to host.
 */
struct __attribute__((packed)) MessageV1 {
  uint8_t id = MESSAGE_ID_MESSAGE;
  uint32_t firmware_version;
  uint8_t payload[]; // We know the size as we know the size from the decrypted outer message. Maxium size is 74 bytes.
};

/**
 * Sent by nodes to perform host discovery.
 */
struct __attribute__((packed)) DiscoveryRequestV1 {
  uint8_t id = MESSAGE_ID_DISCOVERY_REQUEST_V1;
};

/**
 * Sent by host to confirm host discovery.
 */
struct __attribute__((packed)) DiscoveryResponseV1 {
  uint8_t id = MESSAGE_ID_DISCOVERY_RESPONSE_V1;
  uint8_t channel; // 802.15.4 channel to use when sending messages. Must be a valid 802.15.4 channel between 11 and 26.
};

/**
 * Sent by host to force nodes to perform host discovery.
 */
struct __attribute__((packed)) ForgetHostResponseV1 {
  uint8_t id = MESSAGE_ID_FORGET_HOST_RESPONSE_V1;
};

/**
 * Sent by host to node for time syncronization.
 */
struct __attribute__((packed)) PendingTimestampResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_TIMESTAMP_RESPONSE_V1;
  uint64_t timestamp; // unix timestamp in seconds, UTC.
};

/**
 * Sent by host when node has been informed about pending messages.
 * This message allows for the host to provide additional application specific payload.
 */
struct __attribute__((packed)) PendingPayloadResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_PAYLOAD_RESPONSE_V1;
  uint8_t payload[]; // We know the size as we know the size from the decrypted outer message. Max size 78 bytes.
};

/**
 * Sent by host after it has sent all pending messages to a node, so the node can stop listening right away instead
 * of waiting for a timeout. Older hosts don't send this, so nodes must still fall back to a timeout.
 */
struct __attribute__((packed)) PendingCompleteResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_COMPLETE_RESPONSE_V1;
};

/**
 * Sent by host when node has been informed about pending messages.
 * This is part 1/3 of the firmware update process when uisng WiFi. We cannot fit everyting in one message.
 * This can tecnically be omitted if the node already knows about the wifi credentials.
 */
struct __attribute__((packed)) PendingFirmwareWifiCredentialsResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_FIRMWARE_WIFI_CREDENTIALS_RESPONSE_V1;
  char wifi_ssid[32];     // WiFi SSID that node should connect to.
  char wifi_password[32]; // WiFi password that the node should connect to.
  uint32_t identifier;    // Set by host. All firmware update will have the same ID, so node should verify that they are
                          // identical across pending firmware responses.
};

/**
 * Sent by host when node has been informed about pending messages.
 * This is part 2/3 of the firmware update process when uisng WiFi. We cannot fit everyting in one message.
 */
struct __attribute__((packed)) PendingFirmwareChecksumResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_FIRMWARE_CHECKSUM_RESPONSE_V1;
  char md5[32];        // MD5 hash of firmware. Does not include trailing \0
  uint32_t identifier; // Set by host. All firmware update will have the same ID, so node should verify that they are
  // identical across pending firmware responses.
};

/**
 * Sent by host when node has been informed about pending messages.
 * This is part 3/3 of the firmware update process when uisng WiFi. We cannot fit everyting in one message.
 * After this message, firmware update will proceed, given that wifi credentials have been proided earlier.
 */
struct __attribute__((packed)) PendingFirmwareUrlResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_FIRMWARE_URL_RESPONSE_V1;
  char url[74];        // url where to find firmware binary. Note the max file path.
  uint32_t identifier; // Set by host. All firmware update will have the same ID, so node should verify that they are
  // identical across pending firmware responses.
};

/**
 * Sent by host when node has been informed about pending messages, to offer a firmware update over 802.15.4.
 * The node then asks for the firmware with FirmwareChunkRequestV1.
 */
struct __attribute__((packed)) PendingFirmwareOtaResponseV1 {
  uint8_t id = MESSAGE_ID_PENDING_FIRMWARE_OTA_RESPONSE_V1;
  uint32_t identifier;       // Set by host, and changes when the offered firmware changes. Used in all messages for
                             // this firmware update.
  uint32_t size;             // Size of the firmware, in bytes.
  char md5[32];              // MD5 hash of the firmware, in lowercase hex. Does not include trailing \0
  uint32_t firmware_version; // Firmware version of the firmware, or 0 if unknown. A node that already runs this
                             // version reports success right away instead of updating.
};

/**
 * Sent by node to ask for the next chunks of the firmware offered in PendingFirmwareOtaResponseV1.
 * The host answers with one FirmwareChunkResponseV1 per chunk, starting at offset. If the host does not have all of
 * them, it sends the ones it has, followed by one FirmwareChunkUnavailableResponseV1 for the first chunk it does not
 * have.
 */
struct __attribute__((packed)) FirmwareChunkRequestV1 {
  uint8_t id = MESSAGE_ID_FIRMWARE_CHUNK_REQUEST_V1;
  uint32_t identifier; // From PendingFirmwareOtaResponseV1.
  uint32_t offset;     // Offset in the firmware of the first chunk, in bytes.
  uint8_t count;       // Number of chunks wanted. Each chunk has up to FIRMWARE_CHUNK_MAX_DATA_SIZE bytes.
};

/**
 * Sent by host with one chunk of the firmware. All chunks but the last in the firmware are full, with
 * FIRMWARE_CHUNK_MAX_DATA_SIZE bytes. A chunk can get lost, so the node asks again from the first offset it is
 * missing.
 */
struct __attribute__((packed)) FirmwareChunkResponseV1 {
  uint8_t id = MESSAGE_ID_FIRMWARE_CHUNK_RESPONSE_V1;
  uint32_t identifier; // From PendingFirmwareOtaResponseV1.
  uint32_t offset;     // Offset in the firmware of this chunk, in bytes.
  uint8_t data[];      // We know the size as we know the size from the decrypted outer message. Max size
                       // FIRMWARE_CHUNK_MAX_DATA_SIZE bytes.
};

// Maximum number of firmware bytes in one FirmwareChunkResponseV1.
constexpr uint8_t FIRMWARE_CHUNK_MAX_DATA_SIZE = MAX_MESSAGE_SIZE - sizeof(FirmwareChunkResponseV1);

// Why the host could not send the requested chunks. See FirmwareChunkUnavailableResponseV1.
constexpr uint8_t FIRMWARE_CHUNK_UNAVAILABLE_RETRY_LATER = 0; // Not available yet. Ask again after retry_after_ms.
constexpr uint8_t FIRMWARE_CHUNK_UNAVAILABLE_ABORT = 1;       // Will not be available. Stop the firmware update.

/**
 * Sent by host instead of FirmwareChunkResponseV1 when it cannot send the requested chunks.
 */
struct __attribute__((packed)) FirmwareChunkUnavailableResponseV1 {
  uint8_t id = MESSAGE_ID_FIRMWARE_CHUNK_UNAVAILABLE_RESPONSE_V1;
  uint32_t identifier;     // From FirmwareChunkRequestV1.
  uint32_t offset;         // From FirmwareChunkRequestV1.
  uint8_t reason;          // One of FIRMWARE_CHUNK_UNAVAILABLE_*.
  uint16_t retry_after_ms; // For FIRMWARE_CHUNK_UNAVAILABLE_RETRY_LATER, when to ask again.
};

// Result of a firmware update over 802.15.4. See FirmwareOtaResultV1.
constexpr uint8_t FIRMWARE_OTA_RESULT_SUCCESS = 0;         // Firmware written and verified. Node restarts.
constexpr uint8_t FIRMWARE_OTA_RESULT_ALREADY_UPDATED = 1; // Node already runs the offered firmware version.
constexpr uint8_t FIRMWARE_OTA_RESULT_TIMEOUT = 2;         // Host stopped answering, or did not send data in time.
constexpr uint8_t FIRMWARE_OTA_RESULT_ABORTED = 3;         // Host answered FIRMWARE_CHUNK_UNAVAILABLE_ABORT.
constexpr uint8_t FIRMWARE_OTA_RESULT_INVALID = 4;         // MD5 mismatch, or not a valid firmware image.
constexpr uint8_t FIRMWARE_OTA_RESULT_FLASH_ERROR = 5;     // No room, or writing to flash failed.

/**
 * Sent by node when a firmware update over 802.15.4 has finished, successfully or not.
 */
struct __attribute__((packed)) FirmwareOtaResultV1 {
  uint8_t id = MESSAGE_ID_FIRMWARE_OTA_RESULT_V1;
  uint32_t identifier; // From PendingFirmwareOtaResponseV1.
  uint8_t result;      // One of FIRMWARE_OTA_RESULT_*.
};

}; // namespace Ieee802154NetworkShared
