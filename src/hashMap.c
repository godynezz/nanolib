#define NANO_DEBUG
#include <nano.h>

// get a fucking decent hash function
NANODEF int indexFromkey(HashMap *map, char *key) {
  if (!map || !key || !map->bucketArray)
    return -1;
  int buckets = map->bucketArray->size;
  if (buckets <= 0)
    return -1;
  unsigned long h = hash(key);
  return (int)(h % buckets);
}

NANODEF mapItem *NewItem(unsigned long hash, void *data, char *key) {
  mapItem *item = malloc(sizeof(mapItem));
  if (!item)
    return NULL;
  item->data = data;
  item->hash = hash;
  item->key = dupstring(key);
  return item;
}

NANODEF void FreeItem(mapItem *item) {
  free(item->key);
  free(item);
}

NANODEF HashMap *MapInit(int bucket_array_size) {
  HashMap *map = malloc(sizeof(HashMap));
  DinArray *bucket_arr = DinArrInit(sizeof(LinkedList *), 0);
  if (DinArrayResize(bucket_arr, bucket_array_size) != OK) {
    DinArrClean(bucket_arr);
    free(bucket_arr);
    return NULL;
  }

  for (int i = 0; i < bucket_array_size; i++) {
    LinkedList *list = LinkedInit();
    if (!list)
      
    
      if (DinArrAdd(bucket_arr, &list) != OK) {
      for (int i = 0; i <= bucket_arr->tailIndex; i++) {
        LinkedList *l = *(LinkedList **)DinArrGet(bucket_arr, i);
        free(l);
      }
      DinArrClean(bucket_arr);
      free(bucket_arr);
      return NULL;
    }
  }

  map->bucketArray = bucket_arr;
  return map;
}

NANODEF NanoResult MapInsert(HashMap *map, char *key, void *data) {
  mapItem *item = NewItem(hash(key), data, key);
  if (!item)
    return ERR;
  int idx = indexFromkey(map, item->key);
  if (idx < 0)
    return ERR;

  dbglog(INFO, "     key: \"%s\" hash: %lu data: %p", item->key, item->hash,
         item->data);

  LinkedList *l = *(LinkedList **)DinArrGet(map->bucketArray, idx);
  if (l == NULL)
    return ERR;
  dbglog(INFO, "INSERT linkedList at index : %d", idx);

  if (LinkedPush(l, item) != OK) {
    FreeItem(item);
    return ERR;
  }
  return OK;
}

NANODEF mapItem *MapGet(HashMap *map, char *key) {
  if (!map || !key)
    return NULL;
  unsigned long keyhash = hash(key);
  int idx = indexFromkey(map, key);
  dbglog(INFO, "trying to get \"%s\"index : %d, hash : %lu", key, idx);

  if (idx < 0)
    return NULL;
  LinkedList *l = *(LinkedList **)DinArrGet(map->bucketArray, idx);
  if (!l)
    return NULL;

  printf("traina find %lu\n", keyhash);
  for (int i = 0; i < LinkedLen(l); i++) {
    mapItem *item = (mapItem *)LinkedGet(l, i)->data;
    dbglog(INFO, "got item on index : %d", i);
    if (!item)
      break;
    dbglog(INFO, " key: \"%s\" hash: %lu data: %p", item->key, item->hash,
           item->data);
    if (item->hash == keyhash && !strcmp(item->key, key)) {
      puts("return");
      return item;
    }
  }
  return NULL;
}

NANODEF void *MapDelete(HashMap *map, char *key) {
  if (!map || !key)
    return NULL;

  unsigned long keyhash = hash(key);
  int idx = indexFromkey(map, key);
  if (idx < 0)
    return NULL;

  LinkedList *l = *(LinkedList **)DinArrGet(map->bucketArray, idx);
  if (!l)
    return NULL;

  for (int i = 0; i < LinkedLen(l); i++) {
    mapItem *item = (mapItem *)LinkedGet(l, i)->data;
    if (!item)
      continue;
    if (item->hash == keyhash && !strcmp(item->key, key)) {
      mapItem *d = LinkedDelete(l, i);
      void *data = d->data;
      FreeItem(item);
      return data;
    }
  }
  return NULL;
}

NANODEF unsigned long hash(const char *str) {
  unsigned long h = 5381;
  int c;
  const unsigned char *ustr = (const unsigned char *)str;
  while ((c = *ustr++) != 0) {
    h = ((h << 5) + h) + c; /* h * 33 + c */
  }
  return h;
}
