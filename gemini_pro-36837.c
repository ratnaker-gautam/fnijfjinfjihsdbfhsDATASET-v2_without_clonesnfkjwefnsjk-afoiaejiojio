//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>

#define BUFSIZE 1024

// A simple intrusion detection system that monitors file access and system calls

int main(int argc, char **argv) {
  int fd;
  char buf[BUFSIZE];
  struct stat st;
  struct timeval tv;

  // Open the log file
  fd = open("log.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  // Get the current time
  gettimeofday(&tv, NULL);

  // Log the start of the program
  snprintf(buf, BUFSIZE, "%ld.%06ld: Program started\n", tv.tv_sec, tv.tv_usec);
  write(fd, buf, strlen(buf));

  // Loop forever, monitoring file access and system calls
  while (1) {
    // Get the current time
    gettimeofday(&tv, NULL);

    // Check for file access
    if (stat("/etc/passwd", &st) < 0) {
      perror("stat");
      snprintf(buf, BUFSIZE, "%ld.%06ld: Error statting /etc/passwd\n", tv.tv_sec, tv.tv_usec);
      write(fd, buf, strlen(buf));
    } else {
      snprintf(buf, BUFSIZE, "%ld.%06ld: /etc/passwd accessed\n", tv.tv_sec, tv.tv_usec);
      write(fd, buf, strlen(buf));
    }

    // Check for system calls
    if (fork() == 0) {
      execl("/bin/ls", "ls", "-la", NULL);
      perror("execl");
      snprintf(buf, BUFSIZE, "%ld.%06ld: Error executing /bin/ls\n", tv.tv_sec, tv.tv_usec);
      write(fd, buf, strlen(buf));
      exit(1);
    }

    // Sleep for 1 second
    sleep(1);
  }

  // Close the log file
  close(fd);

  return 0;
}