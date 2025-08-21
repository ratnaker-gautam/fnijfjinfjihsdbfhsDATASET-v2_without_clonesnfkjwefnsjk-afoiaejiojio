//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_ARGS 10
#define MAX_LEN 1024

struct timeval start, end;

void measure_time(char *cmd) {
  gettimeofday(&start, NULL);
  system(cmd);
  gettimeofday(&end, NULL);
  printf("[Measured Time] %s: %lf sec\n", cmd, (double)(end.tv_sec - start.tv_sec) + (double)(end.tv_usec - start.tv_usec) / 1000000);
}

int main(int argc, char **argv) {
  // Check for valid arguments
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [command to measure]\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Initialize the arguments array
  char *args[MAX_ARGS];
  int i;
  for (i = 0; i < MAX_ARGS; i++) {
    args[i] = NULL;
  }

  // Parse the input arguments
  int num_args = 0;
  for (i = 1; i < argc; i++) {
    if (strlen(argv[i]) + 1 > MAX_LEN) {
      fprintf(stderr, "Error: Argument %d is too long\n", i);
      exit(EXIT_FAILURE);
    }
    args[num_args] = malloc(strlen(argv[i]) + 1);
    strcpy(args[num_args], argv[i]);
    num_args++;
  }

  // Measure the execution time of the command
  measure_time(args[0]);

  // Free the allocated memory
  for (i = 0; i < num_args; i++) {
    free(args[i]);
  }

  return 0;
}