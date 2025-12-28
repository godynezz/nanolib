#include <nano.h>

NANODEF DynArray *DynArrInit(int itemSize, int startSize) {
  DynArray *arr;
  if (itemSize <= 0 || startSize < 0) {
    dbglog(NANOLOG_ERROR, "%s", "DinArrInit invalid parameters");
    return NULL;
  }
  if (!(arr = malloc(sizeof(DynArray)))) {
    dbglog(NANOLOG_ERROR, "%s", "malloc error");
    return NULL;
  }

  arr->itemSize = itemSize;
  BytesAlloc(&arr->buffer, arr->itemSize * startSize);
  if (!arr->buffer.bytes && startSize > 0) {
    dbglog(NANOLOG_ERROR, "%s", "malloc error");
    free(arr);
    return NULL;
  }

  arr->size = startSize;
  arr->tailIndex = -1;
  dbglog(NANOLOG_INFO, "new DynArray size:%d\nElement size %d", arr->size,
         arr->itemSize);
  return arr;
}

NANODEF NanoResult DynArrAdd(DynArray *arr, void *itemdata) {
  if (!arr || !itemdata) {
    return NANO_ERROR;
  }

  int next = arr->tailIndex + 1;

  if (arr->size <= next) {
    int growth = (arr->size <= 1 ? 2 : arr->size) * NANO_DEFAULT_GROWTH_FACTOR;
    dbglog(NANOLOG_INFO,
           "big index %d (should growth)\n"
           "old size:%d\n"
           "new size:%d\n",
           next, arr->size, growth);

    if (DynArrResize(arr, growth) != NANO_OK) {
      dbglog(NANOLOG_ERROR, "%s", "resize error");
      return NANO_ERROR;
    }
  }

  memcpy((char *)arr->buffer.bytes + next * arr->itemSize, itemdata,
         arr->itemSize); // this loNANO_OKs NANO_OK
  arr->tailIndex = next;
  return NANO_OK;
}

NANODEF void *DynArrGet(DynArray *arr, int pos) {
  if (!arr || !arr->buffer.bytes) {
    dbglog(NANOLOG_ERROR, "%s", "get internal error : NULL pointer");
    return NULL;
  }
  if (pos > arr->tailIndex) {
    dbglog(NANOLOG_ERROR, "get internal error : index %d out of bound", pos);
    return NULL;
  }
  // yes its stupid but the compiler stops compleining
  return ((char *)arr->buffer.bytes + pos * arr->itemSize);
}

NANODEF NanoResult DynArrDelete(DynArray *arr, int pos) {
  if (!arr || !arr->buffer.bytes) {
    return NANO_ERROR;
  }

  if (pos > arr->tailIndex || !arr->buffer.bytes) {
    dbglog(NANOLOG_PANIC, "%s", "delete internal error");
    return NANO_ERROR;
  }

  int tomove = (arr->tailIndex - pos - 1) * arr->itemSize;
  memmove((char *)arr->buffer.bytes + pos * arr->itemSize,
          (char *)arr->buffer.bytes + (pos + 1) * arr->itemSize, tomove);

  arr->tailIndex--;

  return NANO_OK;
}

NANODEF NanoResult DynArrPushMany(DynArray *arr, Bytes *itemdata, int count) {
  if (!arr || !itemdata || count <= 0) {
    return NANO_ERROR;
  }

  if (itemdata->len % arr->itemSize != 0) {
    return NANO_ERROR;
  }

  int growth = arr->tailIndex + 1 + count;

  if (DynArrResize(arr, growth) != NANO_OK) {
    return NANO_ERROR;
  }

  dbglog(NANOLOG_INFO,
         "pushing many items %d\n"
         "old size:%d\n"
         "new size:%d\n",
         count, arr->size, growth);
  memmove((char *)arr->buffer.bytes + (arr->tailIndex + 1) * arr->itemSize,
          itemdata->bytes, count * arr->itemSize);
  arr->tailIndex += count;

  return NANO_OK;
}

NANODEF NanoResult DynArrSwap(DynArray *arr, int pos1, int pos2) {
  if (!arr || !arr->buffer.bytes) {
    dbglog(NANOLOG_ERROR, "%s", "get internal error : NULL pointer");
    return NANO_ERROR;
  }

  if (!(IS_BETWEEN(pos1, 0, arr->tailIndex) &&
        IS_BETWEEN(pos2, 0, arr->tailIndex))) {
    dbglog(NANOLOG_WARNING, "NANO_OOB %d %d for size %d", pos1, pos2,
           arr->size);
    return NANO_OOB;
  }

  if (pos1 == pos2)
    return NANO_OK;

  void *buf = malloc(arr->itemSize);
  void *item, *item2;
  item = item2 = NULL;

  if (!buf) {
    dbglog(NANOLOG_ERROR, "%s", "NULL pointer");
    return NANO_ERROR;
  }

  item = DynArrGet(arr, pos1);
  item2 = DynArrGet(arr, pos2);
  if (!(item && item2))
    return NANO_ERROR;

  memcpy(buf, item, arr->itemSize);
  memcpy(item, item2, arr->itemSize);
  memcpy(item2, buf, arr->itemSize);

  free(buf);
  return NANO_OK;
}

NANODEF NanoResult DynArrResize(DynArray *arr, int newSize) {
  if (!arr || newSize < 0) {
    return NANO_ERROR;
  }

  if (newSize <= arr->tailIndex) {
    dbglog(NANOLOG_WARNING,
           "requested size %d is smaller than current size %d, ignoring",
           newSize, arr->size);
    return NANO_OOB;
  }
  BytesRealloc(&arr->buffer, newSize * arr->itemSize);
  arr->size = newSize;
  void *tailp =
      (char *)arr->buffer.bytes + (arr->tailIndex + 1) * arr->itemSize;
  void *endp = (char *)arr->buffer.bytes + arr->size * arr->itemSize;
  memset(tailp, 0, (char *)endp - (char *)tailp);

  return NANO_OK;
}

NANODEF NanoResult DynArrClean(DynArray *arr) {
  if (!arr)
    return NANO_ERROR;
  if (BytesFreeContent(&arr->buffer) != NANO_OK)
    return NANO_ERROR;
  arr->size = 0;
  arr->tailIndex = -1;
  return NANO_OK;
}
