#include <nano.h>

NANODEF NanoResult BytesFreeContent(Bytes *bytes) {
  if (!bytes)
    return NANO_ERROR;
  if (bytes->bytes)
    free(bytes->bytes);
  bytes->len = 0;
  bytes->bytes = NULL;
  return NANO_OK;
}

// this shouldn't be used when you already have data on the struct
NANODEF NanoResult BytesAlloc(Bytes *bytes, size_t size) {
  if (!bytes || size == 0)
    return NANO_ERROR;
  bytes->bytes = malloc(size);
  if (!bytes->bytes) {
    return NANO_ERROR;
  }
  bytes->len = size;
  return NANO_OK;
}

NANODEF NanoResult BytesRealloc(Bytes *bytes,
                                size_t new_size) { // this is safe i think
  if (!bytes)
    return NANO_ERROR;
  if (new_size == 0) {
    BytesFreeContent(bytes);
    return NANO_OK;
  }
  void *n = realloc(bytes->bytes, new_size);
  if (!n) {
    return NANO_ERROR;
  }
  bytes->bytes = n;
  bytes->len = new_size;
  return NANO_OK;
}
