//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 80 /* The maximum length of a command line */
#define MAX_ARGS 5 /* The maximum number of arguments */

int main(void) {
  char line[MAX_LINE]; /* The command line entered by the user */
  char *args[MAX_ARGS]; /* The arguments to the command */
  int num_args; /* The number of arguments */
  int status; /* The status of the child process */
  pid_t pid; /* The process ID of the child process */

  while (1) {
    printf("osh> "); /* Print the prompt */
    fflush(stdout); /* Flush the output buffer */

    /* Read the command line from the user */
    fgets(line, MAX_LINE, stdin);

    /* Parse the command line into arguments */
    num_args = parse_args(line, args);

    /* If the user entered an empty line, continue to the next iteration of the loop */
    if (num_args == 0) {
      continue;
    }

    /* If the user entered the "exit" command, exit the shell */
    if (strcmp(args[0], "exit") == 0) {
      exit(0);
    }

    /* Create a child process */
    pid = fork();

    /* If the fork() failed, print an error message and exit the shell */
    if (pid < 0) {
      perror("fork");
      exit(1);
    }

    /* If the child process is the child, execute the command */
    if (pid == 0) {
      execvp(args[0], args);

      /* If the execvp() failed, print an error message and exit the child process */
      perror("execvp");
      exit(1);
    }

    /* If the child process is the parent, wait for the child process to complete */
    else {
      wait(&status);
    }
  }

  return 0;
}

/* Parse the command line into arguments */
int parse_args(char *line, char **args) {
  int num_args = 0; /* The number of arguments */
  char *token; /* A pointer to the next token */

  /* Get the first token */
  token = strtok(line, " ");

  /* While there are more tokens, add them to the array of arguments */
  while (token != NULL) {
    args[num_args] = token;
    num_args++;

    /* Get the next token */
    token = strtok(NULL, " ");
  }

  /* Return the number of arguments */
  return num_args;
}