//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define BUF_SIZE 4096

typedef struct {
  int fd;
  char buf[BUF_SIZE];
  size_t len;
} buffer_t;

buffer_t buf;

void sig_handler(int signum) {
  if (signum == SIGUSR1) {
    // Read from /proc/self/smaps
    buf.fd = open("/proc/self/smaps", O_RDONLY);
    if (buf.fd == -1) {
      perror("open");
      exit(EXIT_FAILURE);
    }

    buf.len = read(buf.fd, buf.buf, BUF_SIZE);
    if (buf.len == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    // Close the file descriptor
    close(buf.fd);
  }
}

int main() {
  // Register signal handler
  struct sigaction sa;
  sa.sa_handler = sig_handler;
  sa.sa_flags = SA_RESTART;
  if (sigaction(SIGUSR1, &sa, NULL) == -1) {
    perror("sigaction");
    exit(EXIT_FAILURE);
  }

  // Infinite loop
  while (1) {
    // Wait for SIGUSR1 signal
    pause();

    // Parse the /proc/self/smaps file
    char *ptr = buf.buf;
    while (ptr != NULL) {
      // Find the line that starts with "Private_Clean:"
      if (strncmp(ptr, "Private_Clean:", 14) == 0) {
        // Print the value of "Private_Clean:"
        printf("%s", ptr + 14);
        break;
      }

      // Advance the pointer to the next line
      ptr = strchr(ptr + 1, '\n');
    }
  }

  return 0;
}