#ifndef NANO_H
#define NANO_H

#define NANO_VERSION "0.0.1"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// configuration
// NANO_IMPL : defines if the implementatin will be used
// LOG_META : defines if file and line data will be printed
// LOG_COLORS : sets to use or not colors

// TERMINAL
#define TERM_RESET "\033[0m"
#define TERM_BLACK "\033[0;30m"
#define TERM_RED "\033[0;31m"
#define TERM_GREEN "\033[0;32m"
#define TERM_YELLOW "\033[0;33m"
#define TERM_MAGENTA "\033[0;35m"
#define TERM_BLUE "\033[0;36m"
#define TERM_WHITE "\033[0;37m"

#ifdef LOG_COLORS
#define COLOR_INFO TERM_BLUE
#define COLOR_ERROR TERM_RED
#define COLOR_WARNING TERM_YELLOW
#else
#define COLOR_INFO ""
#define COLOR_ERROR ""
#define COLOR_WARNING ""
#endif

#define NANODEF extern

#define UNUSED(x) (void)(x)

typedef enum { INFO, ERROR, WARNING, PANIC } NanoLogLevel;

typedef enum NanoResult { OK, ERR } NanoResult;

typedef struct Bytes {
  void *B;
  long len;
} Bytes;

void BytesFreeContent(Bytes *bytes) {
  if (bytes->B) {
    free(bytes->B);
    bytes->B = NULL;
  }
  bytes->len = 0;
}

typedef int Boolean;
typedef enum BOOLEAN { FALSE = 0, TRUE = 1 } BOOLEAN;

NANODEF void nanolog(NanoLogLevel level, const char *file, int line, const char *fmt, ...);

#define report(level, fmt, ...) \
  nanolog(level, __FILE__, __LINE__, fmt , __VA_ARGS__)

// IO utilities
NANODEF NanoResult readAll(char *path, Bytes *bp);
NANODEF NanoResult writeBytes(char *path, Bytes *bp);
NANODEF Boolean fileExists(char *path);
NANODEF int file_size(char *path);
NANODEF NanoResult file_delete(char *path);
NANODEF NanoResult file_copy(char *path_source, char *path_dest);

// a .ini parser


// memory and structs
// todo
// a hash map
// linked lists ? double pointers or single

typedef struct Node_t {
  struct Node * back;
  struct Node * next;
  void * data;
} Node;

NANODEF Node * newNode(void) {
  Node * np= malloc(sizeof(Node));
  if(!np) report(PANIC,"%s","malloc error");
  np->back=NULL;
  np->next=NULL;
  np->data=NULL;
  return np;
}

NANODEF void * freeNode(Node*np){
  void * p = np->data;
  free(np);
  return p;
}
typedef struct LinkedList_t {
  struct Node * first;
  struct Node * last; 
} LinkedList;

NANODEF LinkedList * LinkedNew(void);
// creates a new linked list an returns its pointer
// NANODEF  LinkedPushAt(LinkedList_t *list);
// pushes a new elements at the desired indeex if the index is negative the
// element its interpreted  reverseelike in python ex: index = -1 -> Ccreates a
// element  at the end of the array
// NANODEF *{el type} LinkedPopAt(LinkedList_t*list );
// removes a element at the desired index , the indexation howrks as explained
// in LinkedPushAtt
// NANODEF *{el type} LinkedGet(LinkedList_t*list ) ;
//
// get the element at the desired index,indexation explained above

// dinamic array:
//
typedef struct DinArray {
  int item_len;
  Bytes data;
  int end_index;
  // no need to a array lenth varible since bytes strict already have one
} DinArray_t;

/*
DinArrInit
DinArrAdd
DinArrGet
DinArrDelete
DinArrSwap
DinArrPushRaw
*/
// str

NANODEF void stringReplace(char *str, char *replace);
NANODEF void GstringReplace(char *str, char *replace);
NANODEF void stringTrim(char *str);
NANODEF char *stringJoin(char *str1, char *str2);

#endif // NANO_H
#ifdef NANO_IMPL

#define MULTIPLIER 37
NANODEF unsigned int hash(char *str) {
  unsigned int h;
  unsigned char *p;

  h = 0;
  for (p = (unsigned char *)str; *p != '\0'; p++)
    h = MULTIPLIER * h + *p;
  return h;
}

NANODEF NanoResult readAll(char *path, Bytes *bytes) {
  NanoResult result = OK;
  int fsiz;
  FILE *file = NULL;
  int rb;

  if (!fileExists(path))
    return ERR;
  fsiz = file_size(path);
  if (fsiz <= 0) {
    result = ERR;
    goto ret;
  }

  bytes->B = malloc(fsiz); // null checks are gay
  bytes->len = fsiz;
  file = fopen(path, "rb");
  rb = fread(bytes->B, 1, bytes->len, file);
  if (rb != bytes->len) {
    result = ERR;
    goto ret;
  }

ret:
  fclose(file);
  if (result == ERR)
    BytesFreeContent(bytes);
  return result;
}

NANODEF NanoResult writeBytes(char *path, Bytes *bytes) {
  NanoResult result = OK;
  FILE *file;
  int wb;

  file = fopen(path, "wb");
  wb = fwrite(bytes->B, 1, bytes->len, file);
  if ((wb != bytes->len)) {
    result = ERR;
    goto ret;
  }

ret:
  fclose(file);
  return result;
}

NANODEF Boolean fileExists(char *path) {
  FILE *fp;
  Boolean res = FALSE;
  if ((fp = fopen(path, "r")))
    res = TRUE;
  fclose(fp);
  return res;
}

NANODEF int file_size(char *path) {
  if (!fileExists(path))
    return -1;
  FILE *file = fopen(path, "rb");
  if (!file)
    return -1;
  fseek(file, 0, SEEK_END);
  int size = ftell(file);
  fclose(file);
  return size;
}
NANODEF NanoResult file_delete(char *path) { return remove(path); }

NANODEF NanoResult file_copy(char *path_source, char *path_dest) {
  Bytes source;
  if (fileExists(path_source))
    readAll(path_source, &source);
  if (source.B == NULL)
    return ERR;
  writeBytes(path_dest, &source);
  BytesFreeContent(&source);

  return OK;
}

NANODEF void nanolog(NanoLogLevel level, const char *file, int line,
                     const char *fmt, ...) {
  int panic = 0;

#ifdef LOG_META
#define LOG_META_ARGS " -> %s:%d\t:", file, line
#else
  UNUSED(file);
  UNUSED(line);
#define LOG_META_ARGS "\t:\t"
#endif
  switch (level) {

  case INFO:
    fprintf(stderr, COLOR_INFO "INFO" TERM_RESET LOG_META_ARGS);
    break;

  case WARNING:
    fprintf(stderr, COLOR_WARNING "WARNING" TERM_RESET LOG_META_ARGS);
    break;

  case ERROR:
    fprintf(stderr, COLOR_ERROR "ERROR" TERM_RESET LOG_META_ARGS);
    break;

  case PANIC:
    fprintf(stderr, COLOR_ERROR "PANIC" TERM_RESET LOG_META_ARGS);
    panic = 1;
    break;

  default:
    fprintf(stderr, "unknown log level\n");
    break;
  }

  va_list args;
  va_start(args, fmt);
  vfprintf(stderr, fmt, args);
  va_end(args);
  fprintf(stderr, "\n");

  if (panic)
    abort();
}

__attribute__((used)) static const char nano_metadata[] =
    "NANO_VERSION : " NANO_VERSION;

#endif // NANO_IMPL
