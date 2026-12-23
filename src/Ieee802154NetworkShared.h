// Copyright (c) Johan Böhlin
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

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

// Device information, like chip, flash size and how firmware is updated. See DeviceInfoV1.
constexpr uint8_t MESSAGE_ID_DEVICE_INFO_V1 = 0x50;
constexpr uint8_t MESSAGE_ID_SEND_DEVICE_INFO_RESPONSE_V1 = 0x51;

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

/**
 * Sent by node to tell the host about itself, like what chip it has and how its firmware is updated. Nodes send this
 * after host discovery, after their firmware changed, when the fields of the application change, and when the host
 * asks with SendDeviceInfoResponseV1.
 *
 * The fields are tag-length-value fields, one after the other: [tag][length][value]... See DEVICE_INFO_TAG_* for
 * the tags, and DeviceInfoWriter and DeviceInfoReader to write and read them. Receivers skip fields with tags they
 * don't know, so new fields can be added without a new message.
 *
 * If the fields don't fit in one message, the node sends them in several parts, with whole fields in each part. A
 * receiver that gets part 0 can forget the fields from earlier parts, and has all fields after the last part.
 */
struct __attribute__((packed)) DeviceInfoV1 {
  uint8_t id = MESSAGE_ID_DEVICE_INFO_V1;
  uint8_t part;     // Index of this part, from 0 to parts - 1.
  uint8_t parts;    // Number of parts, at least 1.
  uint8_t fields[]; // We know the size as we know the size from the decrypted outer message. Max size
                    // DEVICE_INFO_MAX_FIELDS_SIZE bytes.
};

/**
 * Sent by host when node has been informed about pending messages, to ask the node to send DeviceInfoV1.
 */
struct __attribute__((packed)) SendDeviceInfoResponseV1 {
  uint8_t id = MESSAGE_ID_SEND_DEVICE_INFO_RESPONSE_V1;
};

// Maximum number of field bytes in one DeviceInfoV1.
constexpr uint8_t DEVICE_INFO_MAX_FIELDS_SIZE = MAX_MESSAGE_SIZE - sizeof(DeviceInfoV1);
// Maximum size of a field value, so that any field fits in one DeviceInfoV1.
constexpr uint8_t DEVICE_INFO_MAX_VALUE_SIZE = DEVICE_INFO_MAX_FIELDS_SIZE - 2;
// Maximum size of a string value. Longer strings are cut.
constexpr uint8_t DEVICE_INFO_MAX_STRING_SIZE = 32;

// Tags of DeviceInfoV1 fields. The node library sets tags below DEVICE_INFO_TAG_APPLICATION_FIRST. The application
// can set its own fields, with tags from DEVICE_INFO_TAG_APPLICATION_FIRST.
//
// Value types:
// - Integer: unsigned and little-endian, 1 to 4 bytes. Writers use as few bytes as the value needs.
// - Version: 3 bytes, major, minor and patch.
// - String: UTF-8 without a trailing \0, at most DEVICE_INFO_MAX_STRING_SIZE bytes.
constexpr uint8_t DEVICE_INFO_TAG_CHIP_MODEL = 0x01;        // Integer, 1 byte. An esp_chip_model_t, like 13 for the
                                                            // ESP32-C6. Same values in all ESP-IDF versions.
constexpr uint8_t DEVICE_INFO_TAG_CHIP_REVISION = 0x02;     // Integer. Major * 100 + minor, like 1 for v0.1.
constexpr uint8_t DEVICE_INFO_TAG_FLASH_SIZE = 0x03;        // Integer. Flash size, in bytes.
constexpr uint8_t DEVICE_INFO_TAG_PSRAM_SIZE = 0x04;        // Integer. PSRAM size, in bytes. Left out without PSRAM.
constexpr uint8_t DEVICE_INFO_TAG_MAX_FIRMWARE_SIZE = 0x05; // Integer. Largest firmware the node can update to, in
                                                            // bytes. Size of the partition the next update goes to.
constexpr uint8_t DEVICE_INFO_TAG_FIRMWARE_UPDATE = 0x06;   // Integer. One of DEVICE_INFO_FIRMWARE_UPDATE_*.
constexpr uint8_t DEVICE_INFO_TAG_FLAGS = 0x07;             // Integer. DEVICE_INFO_FLAG_* bits.
constexpr uint8_t DEVICE_INFO_TAG_IDF_VERSION = 0x08;       // Version. ESP-IDF version.
constexpr uint8_t DEVICE_INFO_TAG_LIBRARY_VERSION = 0x09;   // Version. Node library version.
constexpr uint8_t DEVICE_INFO_TAG_HARDWARE = 0x0A;          // String. Hardware, like the name of the board. Set by the
                                                            // application, left out if not set.
constexpr uint8_t DEVICE_INFO_TAG_APPLICATION_FIRST = 0x80; // First tag for fields set by the application.

// How the node updates its firmware. See DEVICE_INFO_TAG_FIRMWARE_UPDATE.
constexpr uint8_t DEVICE_INFO_FIRMWARE_UPDATE_NONE = 0; // Node cannot update its firmware.
constexpr uint8_t DEVICE_INFO_FIRMWARE_UPDATE_WIFI = 1; // With PendingFirmwareWifiCredentialsResponseV1 and so on.
constexpr uint8_t DEVICE_INFO_FIRMWARE_UPDATE_IEEE802154 = 2; // With PendingFirmwareOtaResponseV1 and so on.

// Bits of DEVICE_INFO_TAG_FLAGS.
// The bootloader rolls back a new firmware that the node has not accepted (CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE).
constexpr uint32_t DEVICE_INFO_FLAG_ROLLBACK = 1 << 0;

/**
 * Writes DeviceInfoV1 fields to a buffer. A field that doesn't fit in the buffer is left out, and then the add method
 * returns false. Fields added after it can still fit.
 */
class DeviceInfoWriter {
public:
  DeviceInfoWriter(uint8_t *buffer, size_t capacity) : _buffer(buffer), _capacity(capacity) {}

  /**
   * Adds an integer field, with as few bytes as the value needs.
   */
  bool addUint(uint8_t tag, uint32_t value) {
    uint8_t bytes[sizeof(value)];
    uint8_t length = 0;
    do {
      bytes[length++] = value & 0xFF;
      value >>= 8;
    } while (value != 0);
    return add(tag, bytes, length);
  }

  /**
   * Adds a version field.
   */
  bool addVersion(uint8_t tag, uint8_t major, uint8_t minor, uint8_t patch) {
    const uint8_t bytes[] = {major, minor, patch};
    return add(tag, bytes, sizeof(bytes));
  }

  /**
   * Adds a string field, cut to DEVICE_INFO_MAX_STRING_SIZE bytes. A string is never cut inside a UTF-8 character.
   */
  bool addString(uint8_t tag, const char *value) {
    if (value == nullptr) {
      return false;
    }
    uint8_t length = 0;
    while (length < DEVICE_INFO_MAX_STRING_SIZE && value[length] != '\0') {
      length++;
    }
    if (value[length] != '\0') {
      // Cut. Step back to the start of the character the cut is in.
      while (length > 0 && (static_cast<uint8_t>(value[length]) & 0xC0) == 0x80) {
        length--;
      }
    }
    return add(tag, reinterpret_cast<const uint8_t *>(value), length);
  }

  /**
   * Adds a field with any value, of at most DEVICE_INFO_MAX_VALUE_SIZE bytes.
   */
  bool add(uint8_t tag, const uint8_t *value, size_t length) {
    if (length > DEVICE_INFO_MAX_VALUE_SIZE || _capacity - _size < 2 + length) {
      return false;
    }
    _buffer[_size++] = tag;
    _buffer[_size++] = static_cast<uint8_t>(length);
    if (length > 0) {
      memcpy(&_buffer[_size], value, length);
    }
    _size += length;
    return true;
  }

  /**
   * Number of bytes written to the buffer.
   */
  size_t size() const { return _size; }

private:
  uint8_t *_buffer;
  size_t _capacity;
  size_t _size = 0;
};

/**
 * A DeviceInfoV1 field, from DeviceInfoReader. Points into the buffer the reader reads.
 */
struct DeviceInfoField {
  uint8_t tag = 0;
  uint8_t length = 0;
  const uint8_t *value = nullptr;

  /**
   * Reads an integer value. Returns false if the value is not 1 to 4 bytes.
   */
  bool toUint(uint32_t &out) const {
    if (length < 1 || length > sizeof(out)) {
      return false;
    }
    out = 0;
    for (uint8_t i = 0; i < length; i++) {
      out |= static_cast<uint32_t>(value[i]) << (8 * i);
    }
    return true;
  }

  /**
   * Reads a version value. Returns false if the value is shorter than 3 bytes. Bytes after the first 3 are ignored.
   */
  bool toVersion(uint8_t &major, uint8_t &minor, uint8_t &patch) const {
    if (length < 3) {
      return false;
    }
    major = value[0];
    minor = value[1];
    patch = value[2];
    return true;
  }

  /**
   * Copies a string value to out, with a trailing \0. A value that doesn't fit is cut. Returns the length of the
   * copied string.
   */
  size_t toString(char *out, size_t out_size) const {
    if (out_size == 0) {
      return 0;
    }
    size_t copied = length < out_size - 1 ? length : out_size - 1;
    if (copied > 0) {
      memcpy(out, value, copied);
    }
    out[copied] = '\0';
    return copied;
  }
};

/**
 * Reads DeviceInfoV1 fields from a buffer, one at a time:
 *
 *   DeviceInfoReader reader(device_info->fields, size - sizeof(DeviceInfoV1));
 *   DeviceInfoField field;
 *   while (reader.next(field)) {
 *     switch (field.tag) { ... }
 *   }
 */
class DeviceInfoReader {
public:
  DeviceInfoReader(const uint8_t *fields, size_t size) : _fields(fields), _size(size) {}

  /**
   * Reads the next field. Returns false after the last field, and if the next field is cut off (see truncated()).
   */
  bool next(DeviceInfoField &field) {
    if (_size - _offset < 2) {
      _truncated = _offset != _size;
      return false;
    }
    uint8_t length = _fields[_offset + 1];
    if (_size - _offset - 2 < length) {
      _truncated = true;
      return false;
    }
    field.tag = _fields[_offset];
    field.length = length;
    field.value = &_fields[_offset + 2];
    _offset += 2 + length;
    return true;
  }

  /**
   * True if the buffer ended inside a field. The fields before it are valid.
   */
  bool truncated() const { return _truncated; }

private:
  const uint8_t *_fields;
  size_t _size;
  size_t _offset = 0;
  bool _truncated = false;
};

}; // namespace Ieee802154NetworkShared
