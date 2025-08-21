//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <dirent.h>
#include <sys/wait.h>

#define MAX_CMD 1024
#define MAX_ARGS 128

char *args[MAX_ARGS];
char *commands[] = {"ls", "cat", "pwd", "cd", "exit"};

void print_prompt() {
  char hostname[256];
  char username[256];
  char cwd[256];

  gethostname(hostname, sizeof(hostname));
  getlogin_r(username, sizeof(username));
  getcwd(cwd, sizeof(cwd));

  printf("%s@%s:%s> ", username, hostname, cwd);
}

int parse_cmd(char *line) {
  int i = 0;
  char *token;

  token = strtok(line, " ");
  while (token != NULL && i < MAX_ARGS) {
    args[i++] = token;
    token = strtok(NULL, " ");
  }
  return i;
}

int execute_cmd(int argc, char *argv[]) {
  pid_t pid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Child process
    execvp(argv[0], argv);
    exit(1);
  } else if (pid > 0) {
    // Parent process
    wait(&status);
  } else {
    // Error
    perror("fork");
    return 1;
  }
  return 0;
}

int built_in_cmd() {
  int i;

  for (i = 0; i < sizeof(commands) / sizeof(commands[0]); i++) {
    if (strcmp(args[0], commands[i]) == 0) {
      return i;
    }
  }
  return -1;
}

void execute_built_in_cmd(int cmd) {
  switch (cmd) {
    case 0: // ls
      system("ls");
      break;
    case 1: // cat
      system("cat");
      break;
    case 2: // pwd
      system("pwd");
      break;
    case 3: // cd
      if (args[1] == NULL) {
        chdir("/home");
      } else {
        chdir(args[1]);
      }
      break;
    case 4: // exit
      exit(0);
      break;
  }
}

int main() {
  char line[MAX_CMD];
  int argc;

  while (1) {
    print_prompt();
    fgets(line, MAX_CMD, stdin);

    argc = parse_cmd(line);
    if (argc == 0) {
      continue;
    }

    int cmd = built_in_cmd();
    if (cmd >= 0) {
      execute_built_in_cmd(cmd);
    } else {
      execute_cmd(argc, args);
    }
  }

  return 0;
}