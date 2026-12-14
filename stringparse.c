#include "stringparse.h"
#include <stdlib.h>

void registry_add(void *p) {
  if (registry->index == registry->cap) {
    registry->cap = 2 * registry->cap;
    registry->ptr = realloc(registry->ptr, registry->cap * sizeof(void *));
    if (registry->ptr == NULL) {
      printf("OOM\n");
      exit(1);
    }
  }

  registry->ptr[registry->index] = p;
  registry->index++;
}

int scuffedlen(char *str) {
  char *start = str;
  int len = 0;
  while (*str != '\0') {
    len++;
    str++;
  }
  str = start;
  return len;
}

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
    if (c == EOF) {
      exit(0);
    }
    if (c == '\n') {
      break;
    }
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
  registry_add(str);
  registry_add(str->buf);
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
  cmd->redir = NONE;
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
    if (*rawstr->buf == '>') {
      *rawstr->buf = '\0';
      rawstr->buf++;
      cmd->redir = OUTFILE;
      cmd->outfile = malloc(sizeof(string_t));
      if (cmd->outfile == NULL) {
        printf("OOM\n");
        exit(1);
      }
      cmd->outfile->cap = 8;
      cmd->outfile->len = 0;
      cmd->outfile->buf = malloc(cmd->outfile->cap * sizeof(char));
      if (cmd->outfile->buf == NULL) {
        printf("OOM\n");
        exit(1);
      }
      while (*rawstr->buf != '\0') {
        if (cmd->outfile->len + 1 == cmd->outfile->cap) {
          cmd->outfile->cap = 2 * cmd->outfile->cap;
          cmd->outfile->buf =
              realloc(cmd->outfile->buf, cmd->outfile->cap * sizeof(char));
          if (cmd->outfile->buf == NULL) {
            printf("OOM\n");
            exit(1);
          }
        }
        if (*rawstr->buf != ' ') {
          cmd->outfile->buf[cmd->outfile->len] = *rawstr->buf;
          cmd->outfile->len++;
          rawstr->buf++;
        } else {
          rawstr->buf++;
        }
      }
      cmd->outfile->buf[cmd->outfile->len] = '\0';
      break;
    }
    if (*rawstr->buf == '<') {
      *rawstr->buf = '\0';
      rawstr->buf++;
      cmd->redir = INFILE;
      cmd->infile = malloc(sizeof(string_t));
      if (cmd->infile == NULL) {
        printf("OOM\n");
        exit(1);
      }
      cmd->infile->cap = 8;
      cmd->infile->len = 0;
      cmd->infile->buf = malloc(cmd->infile->cap * sizeof(char));
      if (cmd->infile->buf == NULL) {
        printf("OOM\n");
        exit(1);
      }
      while (*rawstr->buf != '\0') {
        if (cmd->infile->len + 1 == cmd->infile->cap) {
          cmd->infile->cap = 2 * cmd->infile->cap;
          cmd->infile->buf =
              realloc(cmd->infile->buf, cmd->infile->cap * sizeof(char));
          if (cmd->infile->buf == NULL) {
            printf("OOM\n");
            exit(1);
          }
        }
        if (*rawstr->buf != ' ') {
          cmd->infile->buf[cmd->infile->len] = *rawstr->buf;
          cmd->infile->len++;
          rawstr->buf++;
        } else {
          rawstr->buf++;
        }
      }
      cmd->infile->buf[cmd->infile->len] = '\0';
      break;
    }
    rawstr->buf++;
  }
  rawstr->buf = start;
  rawstr->len = scuffedlen(rawstr->buf);
  while (*rawstr->buf != '\0') {
    if (*rawstr->buf == ' ') {
      *rawstr->buf = '\0';
    }
    rawstr->buf++;
  }
  rawstr->buf = start;

  for (int _ = 0; _ < rawstr->len + 1; _++) {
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
  registry_add(cmd);

  if (cmd->redir == INFILE) {
    registry_add(cmd->infile);
    registry_add(cmd->infile->buf);
  }

  if (cmd->redir == OUTFILE) {
    registry_add(cmd->outfile);
    registry_add(cmd->outfile->buf);
  }

  registry_add(cmd->argv);
  for (size_t i = 0; i < cmd->cap; i++) {
    registry_add(cmd->argv[i]);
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