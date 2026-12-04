#include <stdio.h>
typedef struct customString {
  int len;
  int cap;
  char *buf;
} string_t;
typedef struct Registry {
  void **ptr;
  size_t cap;
  size_t index;
} registry_t;
extern registry_t *registry;
typedef struct command {
  string_t **argv;
  size_t cap;
  size_t index;
} command_t;
int scuffedcmp(char *str1, char *str2);
string_t *getstr(void);
command_t *parsestr(string_t *rawstr);
char **
create_the_actual_execargs_if_id_have_known_the_syntax_ahead_of_time_i_wouldve_parsed_to_this_but_oh_well(
    command_t *cmd);

void freeall(void);