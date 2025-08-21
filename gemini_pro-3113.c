//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
  int fd;
  char buf[1024];

  // Open the /proc filesystem
  fd = open("/proc", O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  // Read the /proc directory
  while (read(fd, buf, sizeof(buf)) > 0) {
    // Parse the /proc directory entries
    char *ptr = buf;
    while (*ptr != '\0') {
      // Get the process ID
      int pid = atoi(ptr);
      if (pid > 0) {
        // Get the process name
        char name[128];
        sprintf(name, "/proc/%d/comm", pid);
        int fd2 = open(name, O_RDONLY);
        if (fd2 != -1) {
          read(fd2, name, sizeof(name));
          close(fd2);
        }

        // Print the process information
        printf("%d: %s\n", pid, name);
      }

      // Advance to the next entry
      ptr = strchr(ptr, '\n') + 1;
    }
  }

  // Close the /proc filesystem
  close(fd);

  return 0;
}