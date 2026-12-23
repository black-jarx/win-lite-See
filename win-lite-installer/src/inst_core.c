#include "inst_core.h"

uint32_t inst_crc32(const uint8_t *data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) {
            uint32_t mask = (uint32_t)-(int)(crc & 1u);
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }
    return ~crc;
}

int inst_build_bundle_header(inst_bundle_header_t *hdr, uint32_t file_count, const uint8_t *payload, size_t payload_len) {
    if (!hdr) return -1;
    hdr->magic = WL_BUNDLE_MAGIC;
    hdr->version = WL_BUNDLE_VERSION;
    hdr->file_count = file_count;
    hdr->total_payload_bytes = (uint64_t)payload_len;
    hdr->crc32 = (payload && payload_len > 0) ? inst_crc32(payload, payload_len) : 0u;
    return 0;
}

int inst_verify_bundle_header(const inst_bundle_header_t *hdr, const uint8_t *payload, size_t payload_len) {
    if (!hdr) return 0;
    if (hdr->magic != WL_BUNDLE_MAGIC) return 0;
    if (hdr->version != WL_BUNDLE_VERSION) return 0;
    if (hdr->total_payload_bytes != (uint64_t)payload_len) return 0;
    uint32_t expected = (payload && payload_len > 0) ? inst_crc32(payload, payload_len) : 0u;
    return (hdr->crc32 == expected) ? 1 : 0;
}
