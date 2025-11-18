#define NANO_DEBUG
#include <nano.h>
#include <string.h>

NANODEF char *stringReplace(char *str, char *orig, char *replace) {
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

NANODEF char *GstringReplace(char *str, char *orig, char *replace) {
  if (!str || !orig || !replace)
    return NULL;
  if (!strlen(orig))
    return dupstring(str);

  char *tmp = stringReplace(str, orig, replace);
  if (!tmp)
    return dupstring(str);

  char *ret = tmp;

  while ((tmp = stringReplace(ret, orig, replace))) {
    free(ret);
    ret = tmp;
  }

  return ret;
}

NANODEF char *dupstring(char *str) {
  char *str1 = malloc(strlen(str) + 1);
  strcpy(str1, str);
  return str1;
}

NANODEF void stringTrim(char *str) {
  if (str == NULL)
    return;

  // Trim leading whitespace
  char *tmp = str;
  while (*tmp == ' ' || *tmp == '\t') {
    tmp++;
  }

  // Move trimmed string to the beginning
  if (tmp != str) {
    char *dst = str;
    while (*tmp != '\0') {
      *dst++ = *tmp++;
    }
    *dst = '\0';
  }

  // Trim trailing whitespace
  int len = strlen(str);
  if (len > 0) {
    char *end = str + len - 1;
    while (end >= str && (*end == ' ' || *end == '\t')) {
      end--;
    }
    *(end + 1) = '\0';
  }
}

NANODEF char *stringJoin(char *str1, char *str2) {
  char *ret = malloc(strlen(str1) + strlen(str2) + 1);
  strcat(ret, str1);
  strcat(ret, str2);
  return ret;
}
