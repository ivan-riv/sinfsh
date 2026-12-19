#include "stringparse.h"
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
registry_t *registry;

int main() {
  string_t *raw;
  command_t *cmd;
  char **exec_args;
  pid_t pid;
  char cwd[PATH_MAX];
  char cd_path[PATH_MAX];
  char *cd_path_ptr = cd_path;
  typedef struct Builtin {
    char *cd;
    char *exit;
    char *exec;
  } builtins_t;

  builtins_t b = {.cd = "cd", .exit = "exit", .exec = "exec"};

  while (69) {
    registry = malloc(sizeof(registry_t));
    registry->cap = 24;
    registry->index = 0;
    registry->ptr = malloc(registry->cap * sizeof(void *));
    getcwd(cwd, sizeof(cwd));
    printf("%s> ", cwd);
    raw = getstr();
    if (raw->buf == NULL || raw->len == 0) {
      goto skip_fork;
    }
    if (scuffedcmp(raw->buf, b.exit) == 0) {
      return 0;
    }
    cmd = parsestr(raw);

    exec_args =
        create_the_actual_execargs_if_id_have_known_the_syntax_ahead_of_time_i_wouldve_parsed_to_this_but_oh_well(
            cmd);

    if (exec_args[0] == NULL) {
      goto skip_fork;
    }

    // cd
    if (scuffedcmp(exec_args[0], b.cd) == 0) {
      cd_path_ptr = exec_args[1];
      if (cd_path_ptr == NULL) {
        cd_path_ptr = getenv("HOME");
      }
      if (cd_path_ptr == NULL) {
        printf("cd: Home not set\n");
      }
      int chdir_status = chdir(cd_path_ptr);
      if (chdir_status != 0) {
        perror("chdir");
      }
      goto skip_fork;
    }

    if (scuffedcmp(exec_args[0], b.exec) == 0) {
      execvp(exec_args[1], &exec_args[1]);
      perror("execvp");
      _exit(127);
    }

    pid = fork();
    if (pid < 0) {
      perror("fork");
    } else if (pid == 0) {
      if (cmd->redir == INFILE) {
        int fd = open(cmd->infile->buf, O_RDONLY);
        if (fd == -1) {
          perror("open");
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
      }
      if (cmd->redir == OUTFILE) {
        int fd = open(cmd->outfile->buf, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1) {
          perror("open");
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
      }
      execvp(exec_args[0], exec_args);
      perror("execvp");
      _exit(127);
    } else {
      int status = 0;
      int waitpid_status = waitpid(pid, &status, 0);
      if (waitpid_status < 0) {
        perror("waitpid");
      }
    }
  skip_fork:
    freeall();
  }
  return 0;
}
