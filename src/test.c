#include <assert.h>
#include <nano.h>

int main(void) {
  nanolog_setflags((LOG_COLOR_FLAG | LOG_META_FLAG));
  report(NANOLOG_INFO, "%s",
         "real man dont write tests"); //of course i'll write them anytime
                                       //before ferrari get a world champ in f1
  return 0;
}
