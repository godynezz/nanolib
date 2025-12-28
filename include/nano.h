#ifndef NANO_H
#define NANO_H

/////////////////////
//     includes    //
/////////////////////
#include <stdarg.h>
#include <stdbool.h>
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
#define IS_BETWEEN(num, min, max) (num >= min && num <= max)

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

#define NANO_DEFAULT_GROWTH_FACTOR 1.5

// typedefs

typedef struct Bytes_t {
  void *bytes;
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
  int size;
  int itemSize;
  int tailIndex;
  Bytes buffer;
} DynArray;

typedef struct hashMapItem_t {
  unsigned long hash;
  void *data;
  char *key;
} mapItem;

typedef struct HashMap_t {
  DynArray *bucketArray;
} HashMap;

// enums

typedef enum {
  NANOLOG_LOG,
  NANOLOG_INFO,
  NANOLOG_ERROR,
  NANOLOG_WARNING,
  NANOLOG_PANIC
} NanoLogLevel;

typedef enum NanoResult { //TODO more specific errors
  NANO_OK,
  NANO_ERROR,
  NANO_OOB, // out of bound
  NANO_CHECK_ERRNO,
} NanoResult;

// globals
extern unsigned char NanologFlags;

//////////////////////
// function defines //
//////////////////////

// logging
NANODEF void nanolog(NanoLogLevel level, FILE *stream, const char *file,
                     int line, const char *fmt, ...);
NANODEF void nanolog_setflags(unsigned char flags);

// IO utilities
NANODEF NanoResult FileCopy(char *pathSource, char *path_dest);
NANODEF NanoResult FileMove(char *path_src, char *path_dest);
NANODEF NanoResult FileDelete(char *path);
NANODEF NanoResult FileAppend(char *path, Bytes *data);
NANODEF NanoResult FileReadAll(char *path, Bytes *data);
NANODEF NanoResult FileWriteBytes(char *path, Bytes *data);
NANODEF bool FileExists(char *path);
NANODEF int FileSize(char *path);

// linked list
NANODEF Node *NodeNew(void);
NANODEF void *NodeFree(Node *np);
NANODEF LinkedList *LinkedInit(void);
NANODEF NanoResult LinkedPush(LinkedList *list, void *data);
NANODEF Node *LinkedPop(LinkedList *list);
NANODEF Node *LinkedGet(LinkedList *list, int pos);
NANODEF void *LinkedRemove(LinkedList *list, int pos);
NANODEF NanoResult LinkedFlush(LinkedList *list,
                               void (*data_free_function)(void *));
NANODEF bool LinkedIsEmpty(LinkedList *list);
NANODEF int LinkedLen(LinkedList *list);

// dinamic array
NANODEF DynArray *DynArrInit(int itemSize, int startSize);
NANODEF NanoResult DynArrAdd(DynArray *arr, void *itemdata);
NANODEF void *DynArrGet(DynArray *arr, int pos);
NANODEF NanoResult DynArrDelete(DynArray *arr, int pos);
NANODEF NanoResult DynArrPushMany(DynArray *arr, Bytes *itemdata, int count);
NANODEF NanoResult DynArrSwap(DynArray *arr, int pos1, int pos2);
NANODEF NanoResult DynArrResize(DynArray *arr, int newSize);
NANODEF NanoResult DynArrClean(DynArray *arr);

// hashmap

NANODEF mapItem *MapItemNew(unsigned long hash, void *data, char *key);
NANODEF void MapItemFree(mapItem *item);
NANODEF HashMap *MapInit(int bucket_size);
NANODEF mapItem *MapGet(HashMap *map, char *key);
NANODEF NanoResult MapPut(HashMap *map, char *key, void *data);
NANODEF void *MapDelete(HashMap *map, char *key);

// string utilities
NANODEF char *StringReplace(char *str, char *orig, char *replace);
NANODEF char *stringReplaceGlobal(char *str, char *orig, char *replace);
NANODEF void StringTrim(char *str);
NANODEF char *StringJoin(char *str1, char *str2);
NANODEF char *StringDup(char *str);

// bytes
NANODEF NanoResult BytesFreeContent(Bytes *bytes);
NANODEF NanoResult BytesRealloc(Bytes *bytes, size_t new_size);
NANODEF NanoResult BytesAlloc(Bytes *bytes, size_t size);

#endif
