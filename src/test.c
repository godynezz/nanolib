#define NANO_DEBUG
#include <nano.h>

#include <assert.h>

int main(void) {
  nanolog_setflags((LOG_COLOR_FLAG | LOG_META_FLAG));
  report(INFO,"%s","this does nothing");
  return 0;
}
