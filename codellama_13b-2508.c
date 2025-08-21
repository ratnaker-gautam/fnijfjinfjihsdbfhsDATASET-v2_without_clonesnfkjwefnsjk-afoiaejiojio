//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 100
#define MAX_ARGS 10

int main(int argc, char *argv[]) {
  char *cmd_str;
  char *cmd_args[MAX_ARGS];
  int cmd_args_len;
  int status;

  printf("Welcome to the post-apocalyptic shell. Enter 'help' for a list of commands.\n");

  while (1) {
    printf("$ ");
    cmd_str = (char *) malloc(MAX_CMD_LEN * sizeof(char));
    fgets(cmd_str, MAX_CMD_LEN, stdin);

    cmd_args_len = parse_args(cmd_str, cmd_args);

    if (strcmp(cmd_args[0], "exit") == 0) {
      break;
    } else if (strcmp(cmd_args[0], "help") == 0) {
      print_help();
    } else {
      if (fork() == 0) {
        execvp(cmd_args[0], cmd_args);
        exit(1);
      }
      wait(&status);
    }

    free(cmd_str);
  }

  return 0;
}

int parse_args(char *cmd_str, char *cmd_args[]) {
  int i = 0;
  char *token;
  token = strtok(cmd_str, " ");
  while (token != NULL) {
    cmd_args[i++] = token;
    token = strtok(NULL, " ");
  }
  return i;
}

void print_help() {
  printf("Available commands:\n");
  printf("exit: Exit the program.\n");
  printf("help: Display this help message.\n");
  printf("Any other command will be executed as a shell script.\n");
}