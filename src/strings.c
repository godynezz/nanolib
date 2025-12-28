#include <nano.h>
#include <string.h>

NANODEF char *StringReplace(char *str, char *orig, char *replace) {
  int replace_size = strlen(replace);
  int orig_size = strlen(orig);
  int str_size = strlen(str);

  char *sub = strstr(str, orig);
  if (sub) {
    int ret_size = str_size - orig_size + replace_size;
    char *ret = malloc(ret_size + 1);
    if (!ret)
      return NULL;
    strncpy(ret, str, (sub - str));
    ret[(sub - str)] = '\0';
    strcat(ret, replace);
    strcat(ret, str + (sub - str) + orig_size);
    return ret;
  }
  return NULL;
}

// it can get nasty if replace also contains original
// since it just calls stringReplace in a loop
//! FIX IT
NANODEF char *StringReplaceGlobal(char *str, char *orig, char *replace) {
  if (!str || !orig || !replace)
    return NULL;
  if (!strlen(orig))
    return StringDup(str);

  char *tmp = StringReplace(str, orig, replace);
  if (!tmp)
    return StringDup(str);

  char *ret = tmp;

  while ((tmp = StringReplace(ret, orig, replace))) {
    free(ret);
    ret = tmp;
  }

  return ret;
}

NANODEF void StringTrim(char *str) {
  if (str == NULL)
    return;

  char *tmp = str;
  while (*tmp == ' ' || *tmp == '\t') {
    tmp++;
  }

  if (tmp != str) {
    char *dst = str;
    while (*tmp != '\0') {
      *dst++ = *tmp++;
    }
    *dst = '\0';
  }

  int len = strlen(str);
  if (len > 0) {
    char *end = str + len - 1;
    while (end >= str && (*end == ' ' || *end == '\t')) {
      end--;
    }
    *(end + 1) = '\0';
  }
}

NANODEF char *StringJoin(char *str1, char *str2) {
  char *ret = malloc(strlen(str1) + strlen(str2) + 1);
  strcat(ret, str1);
  strcat(ret, str2);
  return ret;
}

NANODEF char *StringDup(char *str) {
  char *str1 = malloc(strlen(str) + 1);
  strcpy(str1, str);
  return str1;
}
