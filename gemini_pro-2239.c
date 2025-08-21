//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_ARGS 32
#define MAX_LINE_LENGTH 256

struct args {
  char *argv[MAX_ARGS];
  int argc;
};

void *run_command(void *arg) {
  struct args *args = (struct args *)arg;

  // This is the child process
  execvp(args->argv[0], args->argv);

  // If execvp returns, it means the child process failed to execute the command
  perror(args->argv[0]);
  exit(1);
}

int main() {
  char line[MAX_LINE_LENGTH];
  struct args args[MAX_ARGS];
  pthread_t threads[MAX_ARGS];

  while (1) {
    printf("myshell> ");
    fflush(stdout);

    // Read the command line
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
      printf("\n");
      break;
    }

    // Parse the command line
    char *token = strtok(line, " ");
    args[0].argv[0] = token;
    int argc = 1;
    while (token != NULL && argc < MAX_ARGS) {
      token = strtok(NULL, " ");
      args[0].argv[argc++] = token;
    }
    args[0].argc = argc;

    // Create a thread to run the command
    if (pthread_create(&threads[0], NULL, run_command, &args[0]) != 0) {
      perror("pthread_create");
      exit(1);
    }

    // Wait for the thread to finish
    for (int i = 0; i < argc; i++) {
      if (pthread_join(threads[i], NULL) != 0) {
        perror("pthread_join");
        exit(1);
      }
    }
  }

  return 0;
}