#define NANO_DEBUG
#include <nano.h>

NANODEF NanoResult DinArrayResize(DinArray *arr, int newSize) {
  if (!arr || newSize < 0) {
    return ERR;
  }

  if (newSize <= arr->tailIndex) {
    dbglog(WARNING,
           "requested size %d is smaller than current size %d, ignoring",
           newSize, arr->size);
    return OOB;
  }
  bytesRealloc(&arr->buffer, newSize * arr->itemSize);
  arr->size = newSize;
  void *tailp = (char *)arr->buffer.B + (arr->tailIndex + 1) * arr->itemSize;
  void *endp = (char *)arr->buffer.B + arr->size * arr->itemSize;
  memset(tailp, 0, (char *)endp - (char *)tailp);

  return OK;
}

NANODEF DinArray *DinArrInit(int itemSize, int startSize) {
  DinArray *arr;
  if (itemSize <= 0 || startSize < 0) {
    dbglog(ERROR, "%s", "DinArrInit invalid parameters");
    return NULL;
  }
  if (!(arr = malloc(sizeof(DinArray)))) {
    dbglog(ERROR, "%s", "malloc error");
    return NULL;
  }

  arr->itemSize = itemSize;
  BytesAlloc(&arr->buffer, arr->itemSize * startSize);
  if (!arr->buffer.B && startSize > 0) {
    dbglog(ERROR, "%s", "malloc error");
    free(arr);
    return NULL;
  }

  arr->size = startSize;
  arr->tailIndex = -1;
  dbglog(INFO, "new DinArray size:%d\nElement size %d", arr->size,
         arr->itemSize);
  return arr;
}

NANODEF NanoResult DinArrAdd(DinArray *arr, void *itemdata) {
  if (!arr || !itemdata) {
    return ERR;
  }

  int next = arr->tailIndex + 1;

  if (arr->size <= next) {
    int growth = (arr->size <= 1 ? 2 : arr->size) * GROWTH_FACTOR;
    dbglog(INFO,
           "big index %d (should growth)\n"
           "old size:%d\n"
           "new size:%d\n",
           next, arr->size, growth);

    if (DinArrayResize(arr, growth) != OK) {
      dbglog(ERROR, "%s", "resize error");
      return ERR;
    }
  }

  memcpy((char *)arr->buffer.B + next * arr->itemSize, itemdata,
         arr->itemSize); // this looks ok
  arr->tailIndex = next;
  return OK;
}

NANODEF void *DinArrGet(DinArray *arr, int pos) {
  if (!arr || !arr->buffer.B) {
    dbglog(ERROR, "%s", "get internal error : NULL pointer");
    return NULL;
  }
  if (pos > arr->tailIndex) {
    dbglog(ERROR, "get internal error : index %d out of bound", pos);
    return NULL;
  }
  // yes its stupid but the compiler stops compleining
  return ((char *)arr->buffer.B + pos * arr->itemSize);
}

NANODEF NanoResult DinArrDelete(DinArray *arr, int pos) {
  if (!arr || !arr->buffer.B) {
    return ERR;
  }

  if (pos > arr->tailIndex || !arr->buffer.B) {
    dbglog(PANIC, "%s", "delete internal error");
    return ERR;
  }

  int tomove = (arr->tailIndex - pos - 1) * arr->itemSize;
  memmove((char *)arr->buffer.B + pos * arr->itemSize,
          (char *)arr->buffer.B + (pos + 1) * arr->itemSize, tomove);

  arr->tailIndex--;

  return OK;
}

NANODEF NanoResult DinArrSwap(DinArray *arr, int pos1, int pos2) {
  if (!arr || !arr->buffer.B) {
    dbglog(ERROR, "%s", "get internal error : NULL pointer");
    return ERR;
  }

  if (!(BETWEEN(pos1, 0, arr->tailIndex) && BETWEEN(pos2, 0, arr->tailIndex))) {
    dbglog(WARNING, "OOB %d %d for size %d", pos1, pos2, arr->size);
    return OOB;
  }

  if (pos1 == pos2)
    return OK;

  void *buf = malloc(arr->itemSize);
  void *item, *item2;
  item = item2 = NULL;

  if (!buf) {
    dbglog(ERROR, "%s", "NULL pointer");
    return ERR;
  }

  item = DinArrGet(arr, pos1);
  item2 = DinArrGet(arr, pos2);
  if (!(item && item2))
    return ERR;

  memcpy(buf, item, arr->itemSize);
  memcpy(item, item2, arr->itemSize);
  memcpy(item2, buf, arr->itemSize);

  free(buf);
  return OK;
}

NANODEF NanoResult DinArrPushMany(DinArray *arr, Bytes *itemdata, int count) {
  if (!arr || !itemdata || count <= 0) {
    return ERR;
  }

  if (itemdata->len % arr->itemSize != 0) {
    return ERR;
  }

  int growth = arr->tailIndex + 1 + count;

  if (DinArrayResize(arr, growth) != OK) {
    return ERR;
  }

  dbglog(INFO,
         "pushing many items %d\n"
         "old size:%d\n"
         "new size:%d\n",
         count, arr->size, growth);
  memmove((char *)arr->buffer.B + (arr->tailIndex + 1) * arr->itemSize,
          itemdata->B, count * arr->itemSize);
  arr->tailIndex += count;

  return OK;
}

NANODEF NanoResult DinArrClean(DinArray *arr) {
  if (!arr)
    return ERR;
  if (BytesFreeContent(&arr->buffer) != OK)
    return ERR;
  arr->size = 0;
  arr->tailIndex = -1;
  return OK;
}
