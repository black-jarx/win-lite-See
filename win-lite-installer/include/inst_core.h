#ifndef WL_INST_CORE_H
#define WL_INST_CORE_H

#include <stddef.h>
#include <stdint.h>

#define WL_BUNDLE_MAGIC 0x4E424C57u /* "WLBN" little-endian */
#define WL_BUNDLE_VERSION 1u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t file_count;
    uint64_t total_payload_bytes;
    uint32_t crc32;
} inst_bundle_header_t;

uint32_t inst_crc32(const uint8_t *data, size_t len);
int inst_build_bundle_header(inst_bundle_header_t *hdr, uint32_t file_count, const uint8_t *payload, size_t payload_len);
int inst_verify_bundle_header(const inst_bundle_header_t *hdr, const uint8_t *payload, size_t payload_len);

#endif
