#include <nano.h>

NANODEF NanoResult FileCopy(char *path_source, char *path_dest) {
  Bytes source = {
      .bytes = NULL,
      .len = 0,
  };

  if (FileExists(path_source))
    if (FileReadAll(path_source, &source) == NANO_ERROR)
      return NANO_ERROR;
  if (source.bytes == NULL)
    return NANO_ERROR;
  if (FileWriteBytes(path_dest, &source) == NANO_ERROR)
    return NANO_ERROR;
  BytesFreeContent(&source);
  return NANO_OK;
}

NANODEF NanoResult FileMove(char *path_src, char *path_dest) {
  if (rename(path_src, path_dest) != 0)
    return NANO_ERROR;
  return NANO_OK;
}

NANODEF NanoResult FileDelete(char *path) {
  if (remove(path))
    return NANO_ERROR;
  return NANO_OK;
}

NANODEF NanoResult FileAppend(char *path, Bytes *bytes) {
  NanoResult result = NANO_OK;
  FILE *file;
  int wb;

  if (!(file = fopen(path, "ab"))) {
    result = NANO_ERROR;
    goto ret;
  }
  wb = fwrite(bytes->bytes, 1, bytes->len, file);
  if ((wb != bytes->len)) {
    result = NANO_ERROR;
    goto ret;
  }

ret:
  fclose(file);
  return result;
}

NANODEF NanoResult FileReadAll(char *path, Bytes *bytes) {
  NanoResult result = NANO_OK;
  FILE *file = NULL;

  int fsiz, rb;
  fsiz = rb = 0;

  if (!FileExists(path))
    return NANO_ERROR;
  fsiz = FileSize(path);
  if (fsiz <= 0) {
    result = NANO_ERROR;
    goto ret;
  }

  bytes->bytes = malloc(fsiz);
  file = fopen(path, "rb");
  if (!file || !bytes->bytes) {
    result = NANO_ERROR;
    goto ret;
  }

  bytes->len = fsiz;

  rb = fread(bytes->bytes, 1, bytes->len, file);

  if (rb != bytes->len) {
    result = NANO_ERROR;
    goto ret;
  }

ret:
  fclose(file);
  if (result == NANO_ERROR)
    BytesFreeContent(bytes);
  return result;
}

NANODEF NanoResult FileWriteBytes(char *path, Bytes *bytes) {
  NanoResult result = NANO_OK;
  FILE *file;
  int wb;

  file = fopen(path, "wb");

  if (!file || !bytes->bytes) {
    dbglog(NANOLOG_ERROR, "writeBytes() -> %s",
           !bytes->B ? "nullbytes"
           : !file   ? "null file"
                     : "unknown"); // this is silly
    result = NANO_ERROR;
    goto ret;
  }
  wb = fwrite(bytes->bytes, 1, bytes->len, file);
  if ((wb != bytes->len)) {
    result = NANO_ERROR;
    dbglog(NANOLOG_ERROR, "writeBytes() -> tried to write %d but wrote %d",
           bytes->len, wb);
    goto ret;
  }

ret:
  fclose(file);
  return result;
}

NANODEF bool FileExists(char *path) {
  FILE *fp;
  bool res = false;
  if ((fp = fopen(path, "r")))
    res = true;
  if (fp)
    fclose(fp);
  return res;
}

NANODEF int FileSize(char *path) {
  if (!FileExists(path))
    return -1;
  FILE *file = fopen(path, "rb");
  if (!file)
    return -1;
  fseek(file, 0, SEEK_END);
  int size = ftell(file);
  fclose(file);
  return size;
}
