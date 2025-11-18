#include <nano.h>
unsigned char logflags = 0;

NANODEF void nanolog(NanoLogLevel level, FILE *stream, const char *file,
                     int line, const char *fmt, ...) {

  char *usedcolor;
  char *levelstr;
  levelstr = usedcolor = "";
  switch (level) {

  case INFO:
    levelstr = "%sINFO%s";
    usedcolor = TERM_BLUE;
    break;

  case WARNING:
    levelstr = "%sWARNING%s";
    usedcolor = TERM_YELLOW;
    break;

  case ERROR:
    levelstr = "%sERROR%s";
    usedcolor = TERM_RED;
    break;

  case PANIC:
    levelstr = "%sPANIC%s";
    usedcolor = TERM_RED;
    break;

  default:
    levelstr = "%sLOG%s";
    usedcolor = TERM_WHITE;
    break;
  }

  if (!(logflags & LOG_COLOR_FLAG))
    usedcolor = "";

  fprintf(stream, levelstr, usedcolor, TERM_RESET);
  if (logflags & LOG_META_FLAG) {
    fprintf(stream, " -> %s:%d :", file, line);
  } else {
    fprintf(stream, " :");
  }

  va_list args;
  va_start(args, fmt);
  vfprintf(stream, fmt, args);
  va_end(args);
  fprintf(stream, "\n");

  if (level == PANIC)
    abort();
}

NANODEF void nanolog_setflags(const unsigned char flags) { logflags = flags; }
