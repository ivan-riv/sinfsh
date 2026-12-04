#include "stringparse.h"
#include <stdlib.h>

string_t *getstr() {
  string_t *str = malloc(sizeof(string_t));
  if (str == NULL) {
    printf("OOM\n");
    exit(1);
  }
  str->cap = 4;
  str->len = 0;
  str->buf = malloc(str->cap * sizeof(char));
  if (str->buf == NULL) {
    printf("OOM\n");
    exit(1);
  }

  int c;
  while (69) {
    c = getchar();
    if (c == EOF || c == '\n')
      break;
    if (str->cap == str->len + 1) {
      str->cap = str->cap * 2;
      str->buf = realloc(str->buf, str->cap * sizeof(char));
    }
    if (str->buf == NULL) {
      printf("OOM\n");
      exit(1);
    }
    str->buf[str->len] = c;
    str->len++;
  }
  str->buf[str->len] = '\0';
  str->cap = str->len + 1;
  str->buf = realloc(str->buf, str->cap * sizeof(char));
  if (str->buf == NULL) {
    printf("OOM\n");
    exit(1);
  }
  registry->ptr[registry->index] = str->buf;
  registry->index++;
  registry->ptr[registry->index] = str;
  registry->index++;

  return str;
}

command_t *parsestr(string_t *rawstr) {
  size_t old_cap;
  int in_token = 0;
  if (rawstr == NULL || rawstr->len == 0) {
    return NULL;
  }
  command_t *cmd;
  cmd = malloc(sizeof(command_t));
  if (cmd == NULL) {
    printf("OOM\n");
    exit(1);
  }
  cmd->cap = 8;
  cmd->index = 0;
  cmd->argv = malloc(cmd->cap * sizeof(string_t *));
  if (cmd->argv == NULL) {
    printf("OOM\n");
    exit(1);
  }
  for (size_t i = 0; i < cmd->cap; i++) {
    cmd->argv[i] = malloc(sizeof(string_t));
    if (cmd->argv[i] == NULL) {
      printf("OOM\n");
      exit(1);
    }
  }

  char *start = rawstr->buf;
  while (*rawstr->buf != '\0') {
    if (*rawstr->buf == ' ') {
      *rawstr->buf = '\0';
    }
    rawstr->buf++;
  }
  rawstr->buf = start;

  for (int _ = 0; _ < rawstr->cap; _++) {
    if (cmd->index + 1 == cmd->cap) {
      old_cap = cmd->cap;
      cmd->cap = cmd->cap * 2;
      cmd->argv = realloc(cmd->argv, cmd->cap * sizeof(string_t *));
      if (cmd->argv == NULL) {
        printf("OOM\n");
        exit(1);
      }
      for (size_t i = old_cap; i < cmd->cap; i++) {
        cmd->argv[i] = malloc(sizeof(string_t));
        if (cmd->argv[i] == NULL) {
          printf("OOM\n");
          exit(1);
        }
      }
    }

    if (*rawstr->buf == '\0') {
      in_token = 0;
      rawstr->buf++;
    } else {
      if (in_token == 0) {
        cmd->argv[cmd->index]->buf = rawstr->buf;
        cmd->index++;
      }
      in_token = 1;
      rawstr->buf++;
    }
  }
  rawstr->buf = start;
  registry->ptr[registry->index] = (void *)cmd;
  registry->index++;
  registry->ptr[registry->index] = (void *)cmd->argv;
  registry->index++;
  for (size_t i = 0; i < cmd->cap; i++) {
    if (registry->index + 1 == registry->cap) {
      registry->cap = 2 * registry->cap;
      registry->ptr = realloc(registry->ptr, registry->cap * (sizeof(void *)));
      if (registry->ptr == NULL) {
        printf("OOM\n");
        exit(1);
      }
    }
    registry->ptr[registry->index] = (void *)cmd->argv[i];
    registry->index++;
  }
  return cmd;
}
char **
create_the_actual_execargs_if_id_have_known_the_syntax_ahead_of_time_i_wouldve_parsed_to_this_but_oh_well(
    command_t *cmd) {
  if (cmd == NULL) {
    return NULL;
  }
  char **argv;
  argv = malloc((cmd->index + 1) * sizeof(char *));
  char **startv = argv;
  for (size_t i = 0; (i < cmd->index); i++) {
    argv[i] = cmd->argv[i]->buf;
  }
  argv[cmd->index] = NULL;
  argv = startv;
  registry->ptr[registry->index] = argv;
  registry->index++;
  return argv;
}

int scuffedcmp(char *str1, char *str2) {
  while (*str1 != '\0' && *str2 != '\0') {
    if (*str1 != *str2) {
      return 1;
    }
    str1++;
    str2++;
  }
  if (*str1 == *str2) {
    return 0;
  }
  return 1;
}

void freeall() {
  while (registry->index > 0) {
    registry->index--;
    free(registry->ptr[registry->index]);
  }
  free(registry->ptr);
  free(registry);
}
