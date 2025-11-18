#define NANO_DEBUG
#include <nano.h>

NANODEF NanoResult BytesFreeContent(Bytes *bytes) {
  if (!bytes)
    return ERR;
  if (bytes->B)
    free(bytes->B);
  bytes->len = 0;
  bytes->B = NULL;
  return OK;
}

// this shouldn't be used when you already have data on the struct
NANODEF NanoResult BytesAlloc(Bytes *bytes, size_t size) {
  if (!bytes || size == 0)
    return ERR;
  bytes->B = malloc(size);
  if (!bytes->B) {
    return ERR;
  }
  bytes->len = size;
  return OK;
}

NANODEF NanoResult bytesRealloc(Bytes *bytes,
                                size_t new_size) { // this is safe i think
  if (!bytes)
    return ERR;
  if (new_size == 0) {
    BytesFreeContent(bytes);
    return OK;
  }
  void *n = realloc(bytes->B, new_size);
  if (!n) {
    return ERR;
  }
  bytes->B = n;
  bytes->len = new_size;
  return OK;
}
