// SPDX-License-Identifier: Apache-2.0
#ifndef NANA_NANA_H
#define NANA_NANA_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define NANA_ABI_VERSION 1u
typedef enum nana_status { NANA_OK=0, NANA_INVALID_ARGUMENT=1, NANA_IO_ERROR=2, NANA_FORMAT_ERROR=3, NANA_UNSUPPORTED=4, NANA_OUT_OF_MEMORY=5 } nana_status;
typedef struct nana_format_info { uint32_t abi; uint32_t size; uint64_t sections; uint64_t payload_bytes; } nana_format_info;
nana_status nana_validate_nqon(const char *text, size_t bytes);
nana_status nana_validate_nqonl(const char *text, size_t bytes, size_t *records);
nana_status nana_validate_nqsv(const char *text, size_t bytes, size_t *rows);
nana_status nana_inspect_nqnx(const void *data, size_t bytes, nana_format_info *out);
const char *nana_status_message(nana_status status);
#ifdef __cplusplus
}
#endif
#endif
