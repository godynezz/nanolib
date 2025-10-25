
#define NANO_IMPL
#define LOG_COLORS
#define LOG_META
#include <lib.h>


int main (void){
  Bytes ini_dat ;
  readAll("sample.ini",&ini_dat);
  
  printf("%s",(char*)ini_dat.B);

  file_copy("sample.ini","test.ini");
}
