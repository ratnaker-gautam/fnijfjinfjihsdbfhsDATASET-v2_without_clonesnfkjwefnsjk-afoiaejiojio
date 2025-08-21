//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Neon Blue
#define NEON_BLUE "\033[38;2;0;255;255m"
// Vivid Violet
#define VIVID_VIOLET "\033[38;2;255;0;255m"
// Cyber Yellow
#define CYBER_YELLOW "\033[38;2;255;255;0m"
// Reset
#define RESET "\033[0m"

void print_usage() {
  printf(VIVID_VIOLET "\nUsage: " CYBER_YELLOW "cyberpunk [-h] [-v]\n" RESET);
  printf(NEON_BLUE "Options:\n" RESET);
  printf("  -h, --help     Display this help message and exit\n");
  printf("  -v, --version  Display the version number and exit\n");
}

int main(int argc, char **argv) {
  int opt;

  while ((opt = getopt(argc, argv, "hv")) != -1) {
    switch (opt) {
      case 'h':
        print_usage();
        exit(0);
      case 'v':
        printf(VIVID_VIOLET "cyberpunk version 1.0\n" RESET);
        exit(0);
      default:
        fprintf(stderr, "Invalid option: %c\n", opt);
        print_usage();
        exit(1);
    }
  }

  char *line = NULL;
  size_t len = 0;
  ssize_t nread;

  while ((nread = getline(&line, &len, stdin)) != -1) {
    // Remove trailing newline
    line[strcspn(line, "\n")] = 0;

    if (strcmp(line, "exit") == 0) {
      break;
    } else {
      pid_t child_pid = fork();
      if (child_pid == 0) {
        execlp("/bin/sh", "sh", "-c", line, NULL);
        perror("execlp");
        exit(1);
      } else {
        int status;
        waitpid(child_pid, &status, 0);
      }
    }
  }

  free(line);

  return 0;
}