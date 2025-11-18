#define NANO_DEBUG
#include <nano.h>

NANODEF NanoResult readAll(char *path, Bytes *bytes) {
  NanoResult result = OK;
  FILE *file = NULL;

  int fsiz, rb;
  fsiz = rb = 0;

  if (!fileExists(path))
    return ERR;
  fsiz = file_size(path);
  if (fsiz <= 0) {
    result = ERR;
    goto ret;
  }

  bytes->B = malloc(fsiz);
  file = fopen(path, "rb");
  if (!file || !bytes->B) {
    result = ERR;
    goto ret;
  }

  bytes->len = fsiz;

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

  if (!file || !bytes->B) {
    dbglog(ERROR, "writeBytes() -> %s",
           !bytes->B ? "nullbytes"
           : !file   ? "null file"
                     : "unknown"); // this is silly
    result = ERR;
    goto ret;
  }
  wb = fwrite(bytes->B, 1, bytes->len, file);
  if ((wb != bytes->len)) {
    result = ERR;
    dbglog(ERROR, "writeBytes() -> tried to write %d but wrote %d", bytes->len,
           wb);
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
  if (fp)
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

NANODEF NanoResult file_delete(char *path) {
  if (remove(path))
    return ERR;
  return OK;
}

NANODEF NanoResult file_copy(char *path_source, char *path_dest) {
  Bytes source = {
      .B = NULL,
      .len = 0,
  };
  if (fileExists(path_source))
    if (readAll(path_source, &source) == ERR)
      return ERR;
  if (source.B == NULL)
    return ERR;
  if (writeBytes(path_dest, &source) == ERR)
    return ERR;
  BytesFreeContent(&source);
  return OK;
}

NANODEF NanoResult file_move(char *path_src, char *path_dest) {
  if (rename(path_src, path_dest) != 0)
    return ERR;
  return OK;
}

NANODEF NanoResult file_append(char *path, Bytes *bytes) {
  NanoResult result = OK;
  FILE *file;
  int wb;

  if (!(file = fopen(path, "ab"))) {
    result = ERR;
    goto ret;
  }
  wb = fwrite(bytes->B, 1, bytes->len, file);
  if ((wb != bytes->len)) {
    result = ERR;
    goto ret;
  }

ret:
  fclose(file);
  return result;
}
