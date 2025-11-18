#ifndef NANO_H
#define NANO_H

/////////////////////
//     includes    //
/////////////////////
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

///////////////////
//    defines    //
///////////////////
#define NANO_VERSION "0.0.1"
#ifdef INLINEDEF
#define NANODEF inline
#else
#define NANODEF
#endif

// teminal
#define TERM_RESET "\033[0m"
#define TERM_BLACK "\033[0;30m"
#define TERM_RED "\033[0;31m"
#define TERM_GREEN "\033[0;32m"
#define TERM_YELLOW "\033[0;33m"
#define TERM_MAGENTA "\033[0;35m"
#define TERM_BLUE "\033[0;36m"
#define TERM_WHITE "\033[0;37m"

// log flags
#define LOG_META_FLAG (0x01)
#define LOG_COLOR_FLAG (0x01 << 1)
#define LOG_CLEAR_FLAGS (0x00)

// macros
#define UNUSED(x) (void)(x)
#define BETWEEN(num, min, max) (num >= min && num <= max)

#define report(level, fmt, ...)                                                \
  nanolog(level, stdout, __FILE__, __LINE__, fmt, __VA_ARGS__)

#define reportf(level, stream, fmt, ...)                                       \
  nanolog(level, stream, __FILE__, __LINE__, fmt, __VA_ARGS__)

#ifdef NANO_DEBUG
#define dbglog(level, fmt, ...)                                                \
  nanolog(level, stdout, __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define dbglog(level, fmt, ...)                                                \
  do {                                                                         \
  } while (0)
#endif
#define GROWTH_FACTOR 1.5

// typedefs

typedef int Boolean;

typedef struct Bytes {
  void *B;
  long len;
} Bytes;

typedef struct Node_t {
  struct Node_t *back;
  struct Node_t *next;
  void *data;
} Node;

typedef struct LinkedList_t {
  Node *first;
  Node *last;
  int size;
} LinkedList;

typedef struct DinArray_t {
  int itemSize;
  Bytes buffer;
  int size;
  int tailIndex;
} DinArray;

typedef struct hashMapItem_t {
  unsigned long hash;
  void *data;
  char *key;
} mapItem;
typedef struct HashMap_t {
  DinArray *bucketArray;

} HashMap;

// enums

typedef enum { LOG, INFO, ERROR, WARNING, PANIC } NanoLogLevel;
typedef enum NanoResult {
  OK,
  ERR,
  NANO_CHECK_ERRNO,
  OOB, // out of bound
} NanoResult;
typedef enum BOOLEAN { FALSE = 0, TRUE = 1 } BOOLEAN;

// globals
extern unsigned char logflags;

//////////////////////
// function defines //
//////////////////////

// logging
NANODEF void nanolog(NanoLogLevel level, FILE *stream, const char *file,
                     int line, const char *fmt, ...);
NANODEF void nanolog_setflags(unsigned char flags);
// IO utilities
NANODEF NanoResult readAll(char *path, Bytes *bp);
NANODEF NanoResult writeBytes(char *path, Bytes *bp);
NANODEF Boolean fileExists(char *path);
NANODEF NanoResult file_delete(char *path);
NANODEF NanoResult file_copy(char *path_source, char *path_dest);
NANODEF int file_size(char *path);
NANODEF NanoResult file_move(char *path_src, char *path_dest);
NANODEF NanoResult file_append(char *path, Bytes *);

// linked list
NANODEF Node *newNode(void);
NANODEF void *freeNode(Node *np);
NANODEF LinkedList *LinkedInit(void);
NANODEF Boolean LinkedEmpty(LinkedList *list);
NANODEF NanoResult LinkedPush(LinkedList *list, void *data);
NANODEF Node *LinkedPop(LinkedList *list);
NANODEF Node *LinkedGet(LinkedList *list, int pos);
NANODEF NanoResult LinkedClear(LinkedList *list, void (*dataFree)(void *));
NANODEF int LinkedLen(LinkedList *list);
NANODEF void *LinkedDelete(LinkedList *list, int pos);

// dinamic array
NANODEF DinArray *DinArrInit(int itemSize, int startSize);
NANODEF NanoResult DinArrAdd(DinArray *arr, void *itemdata);
NANODEF void *DinArrGet(DinArray *arr, int pos);
NANODEF NanoResult DinArrDelete(DinArray *arr, int pos);
NANODEF NanoResult DinArrPushMany(DinArray *arr, Bytes *itemdata, int count);
NANODEF NanoResult DinArrSwap(DinArray *arr, int pos1, int pos2);
NANODEF NanoResult DinArrayResize(DinArray *arr, int newSize);
NANODEF NanoResult DinArrClean(DinArray *arr);

// hashmap

NANODEF unsigned long hash(const char *str);
NANODEF void FreeItem(mapItem *item);
NANODEF mapItem *NewItem(unsigned long hash, void *data, char *key);
NANODEF HashMap *MapInit(int bucket_size);
NANODEF NanoResult MapInsert(HashMap *map, char *key, void *data);
NANODEF mapItem *MapGet(HashMap *map, char *key);
NANODEF void *MapDelete(HashMap *map, char *key);

// string utilities
NANODEF char *stringReplace(char *str, char *orig, char *replace);
NANODEF char *GstringReplace(char *str, char *orig, char *replace);
NANODEF void stringTrim(char *str);
NANODEF char *stringJoin(char *str1, char *str2);
NANODEF char *dupstring(char *str);

// bytes
NANODEF NanoResult BytesFreeContent(Bytes *bytes);
NANODEF NanoResult bytesRealloc(Bytes *bytes, size_t new_size);
NANODEF NanoResult BytesAlloc(Bytes *bytes, size_t size);

#endif
