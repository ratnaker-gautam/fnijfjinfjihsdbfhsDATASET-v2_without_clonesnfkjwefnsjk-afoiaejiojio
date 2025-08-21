//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
  int fd, i;
  char buf[1024];

  // Open the /proc directory
  fd = open("/proc", O_RDONLY);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  // Read the directory entries
  while (read(fd, buf, sizeof(buf)) > 0) {
    // Convert the directory entry to a number
    i = atoi(buf);

    // Skip non-numeric entries
    if (i == 0) {
      continue;
    }

    // Get the process status
    snprintf(buf, sizeof(buf), "/proc/%d/status", i);
    fd = open(buf, O_RDONLY);
    if (fd < 0) {
      perror("open");
      continue;
    }

    // Read the process status
    while (read(fd, buf, sizeof(buf)) > 0) {
      // Print the process status
      printf("%s", buf);
    }

    // Close the file
    close(fd);
  }

  // Close the directory
  close(fd);

  return 0;
}