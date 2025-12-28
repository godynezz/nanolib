#include <nano.h>

NANODEF static unsigned long MapHash(const char *str) {
  unsigned long h = 5381;
  int c;
  const unsigned char *ustr = (const unsigned char *)str;
  while ((c = *ustr++) != 0) {
    h = ((h << 5) + h) + c; /* h * 33 + c */
  }
  return h;
}

NANODEF static int indexFromkey(HashMap *map, char *key) {
  if (!map || !key || !map->bucketArray)
    return -1;
  int buckets = map->bucketArray->size;
  if (buckets <= 0)
    return -1;
  unsigned long h = MapHash(key);
  return (int)(h % buckets);
}

NANODEF mapItem *MapItemNew(unsigned long hash, void *data, char *key) {
  mapItem *item = malloc(sizeof(mapItem));
  if (!item)
    return NULL;
  item->data = data;
  item->hash = hash;
  item->key = StringDup(key);
  return item;
}

NANODEF void MapItemFree(mapItem *item) {
  free(item->key);
  free(item);
}

NANODEF HashMap *MapInit(int bucket_array_size) {
  HashMap *map = malloc(sizeof(HashMap));
  DynArray *bucket_arr = DynArrInit(sizeof(LinkedList *), 0);
  if (DynArrResize(bucket_arr, bucket_array_size) != NANO_OK) {
    DynArrClean(bucket_arr);
    free(bucket_arr);
    return NULL;
  }

  for (int i = 0; i < bucket_array_size; i++) {
    LinkedList *list = LinkedInit();
    if (!list)

      if (DynArrAdd(bucket_arr, &list) != NANO_OK) {
        for (int i = 0; i <= bucket_arr->tailIndex; i++) {
          LinkedList *l = *(LinkedList **)DynArrGet(bucket_arr, i);
          free(l);
        }
        DynArrClean(bucket_arr);
        free(bucket_arr);
        return NULL;
      }
  }

  map->bucketArray = bucket_arr;
  return map;
}

NANODEF mapItem *MapGet(HashMap *map, char *key) {
  if (!map || !key)
    return NULL;
  unsigned long keyhash = MapHash(key);
  int idx = indexFromkey(map, key);
  dbglog(NANOLOG_INFO, "trying to get \"%s\"index : %d, hash : %lu", key, idx);

  if (idx < 0)
    return NULL;
  LinkedList *l = *(LinkedList **)DynArrGet(map->bucketArray, idx);
  if (!l)
    return NULL;

  printf("traina find %lu\n", keyhash);
  for (int i = 0; i < LinkedLen(l); i++) {
    mapItem *item = (mapItem *)LinkedGet(l, i)->data;
    dbglog(NANOLOG_INFO, "got item on index : %d", i);
    if (!item)
      break;
    dbglog(NANOLOG_INFO, " key: \"%s\" hash: %lu data: %p", item->key,
           item->hash, item->data);
    if (item->hash == keyhash && !strcmp(item->key, key)) {
      puts("return");
      return item;
    }
  }
  return NULL;
}

NANODEF NanoResult MapPut(HashMap *map, char *key, void *data) {
  mapItem *item = MapItemNew(MapHash(key), data, key);
  if (!item)
    return NANO_ERROR;
  int idx = indexFromkey(map, item->key);
  if (idx < 0)
    return NANO_ERROR;

  dbglog(NANOLOG_INFO, "     key: \"%s\" hash: %lu data: %p", item->key,
         item->hash, item->data);

  LinkedList *l = *(LinkedList **)DynArrGet(map->bucketArray, idx);
  if (l == NULL)
    return NANO_ERROR;
  dbglog(NANOLOG_INFO, "INSERT linkedList at index : %d", idx);

  if (LinkedPush(l, item) != NANO_OK) {
    MapItemFree(item);
    return NANO_ERROR;
  }
  return NANO_OK;
}

NANODEF void *MapDelete(HashMap *map, char *key) {
  if (!map || !key)
    return NULL;

  unsigned long keyhash = MapHash(key);
  int idx = indexFromkey(map, key);
  if (idx < 0)
    return NULL;

  LinkedList *l = *(LinkedList **)DynArrGet(map->bucketArray, idx);
  if (!l)
    return NULL;

  for (int i = 0; i < LinkedLen(l); i++) {
    mapItem *item = (mapItem *)LinkedGet(l, i)->data;
    if (!item)
      continue;
    if (item->hash == keyhash && !strcmp(item->key, key)) {
      mapItem *d = LinkedRemove(l, i);
      void *data = d->data;
      MapItemFree(item);
      return data;
    }
  }
  return NULL;
}
