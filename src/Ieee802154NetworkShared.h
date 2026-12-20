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

}; // namespace Ieee802154NetworkShared
