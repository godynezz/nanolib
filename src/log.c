#include <nano.h>
unsigned char NanologFlags = 0;

NANODEF void nanolog(NanoLogLevel level, FILE *stream, const char *file,
                     int line, const char *fmt, ...) {

  char *usedcolor;
  char *levelstr;
  levelstr = usedcolor = NULL;
  switch (level) {

  case NANOLOG_INFO:
    levelstr = "%sINFO%s";
    usedcolor = TERM_BLUE;
    break;

  case NANOLOG_WARNING:
    levelstr = "%sWARNING%s";
    usedcolor = TERM_YELLOW;
    break;

  case NANOLOG_ERROR:
    levelstr = "%sERROR%s";
    usedcolor = TERM_RED;
    break;

  case NANOLOG_PANIC:
    levelstr = "%sPANIC%s";
    usedcolor = TERM_RED;
    break;

  case NANOLOG_LOG:
  default:
    levelstr = "%sLOG%s";
    usedcolor = TERM_WHITE;
    break;
  }

  if (!(NanologFlags & LOG_COLOR_FLAG))
    usedcolor = "";

  fprintf(stream, levelstr, usedcolor, TERM_RESET);
  if (NanologFlags & LOG_META_FLAG) {
    fprintf(stream, ": %s:%d -> ", file, line);
  } else {
    fprintf(stream, ": ");
  }

  va_list args;
  va_start(args, fmt);
  vfprintf(stream, fmt, args);
  va_end(args);
  fprintf(stream, "\n");

  if (level == NANOLOG_PANIC)
    abort();
}

NANODEF void nanolog_setflags(const unsigned char flags) {
  NanologFlags = flags;
}
