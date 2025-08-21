//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 80 /* 80 characters per line, per command */

// Function prototypes
int parseArgs(char **args, char *line);
int execute(char **args);
int cd(char **args);
int help(char **args);
int exitShell(char **args);

int main(void) {
  char line[MAX_LINE];
  char *args[MAX_LINE/2 + 1]; /* command line (of arguments) has at most
                                   half as many arguments as it has characters
                                   (i.e., every second character is a space) */
  int status;

  do {
    printf("> ");
    fflush(stdout);

    // Read the command line
    if (fgets(line, MAX_LINE, stdin) == NULL) {
      printf("Something went wrong with reading the command line.\n");
      exit(1);
    }

    // Parse the command line into arguments
    if (parseArgs(args, line) == -1) {
      printf("Something went wrong with parsing the command line.\n");
      exit(1);
    }

    // Execute the command
    if (execute(args) == -1) {
      printf("Something went wrong with executing the command.\n");
      exit(1);
    }

    // Update the status
    wait(&status);
  } while (strcmp(args[0], "exit") != 0);

  // Exit the shell
  exitShell(args);

  return 0;
}

int parseArgs(char **args, char *line) {
  int i = 0;
  char *token;

  token = strtok(line, " \n");
  while (token != NULL) {
    args[i] = token;
    i++;
    token = strtok(NULL, " \n");
  }
  args[i] = NULL;

  return 0;
}

int execute(char **args) {
  pid_t pid;
  int status;

  pid = fork();
  if (pid < 0) {
    printf("Something went wrong with forking.\n");
    return -1;
  } else if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      printf("Something went wrong with execvp.\n");
      exit(1);
    }
  } else {
    // Parent process
    wait(&status);
  }

  return 0;
}

int cd(char **args) {
  if (args[1] == NULL) {
    printf("cd: missing argument\n");
    return -1;
  }

  if (chdir(args[1]) == -1) {
    printf("cd: %s: No such file or directory\n", args[1]);
    return -1;
  }

  return 0;
}

int help(char **args) {
  printf("The following commands are built-in:\n");
  printf("  cd\n");
  printf("  help\n");
  printf("  exit\n");
  printf("\n");
  printf("The following commands are external:\n");
  printf("  ls\n");
  printf("  cat\n");
  printf("  grep\n");
  printf("  wc\n");
  printf("  find\n");
  printf("\n");
  printf("Type \"man <command>\" for more information on a specific command.\n");

  return 0;
}

int exitShell(char **args) {
  exit(0);
}