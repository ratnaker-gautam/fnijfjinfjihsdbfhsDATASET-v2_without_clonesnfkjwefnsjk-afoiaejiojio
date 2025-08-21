//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 4096

void usage(char *progname) {
  printf("Usage: %s <damaged_file> <out_file>\n", progname);
  exit(1);
}

int main(int argc, char **argv) {
  if (argc != 3) {
    usage(argv[0]);
  }

  int fd_in, fd_out;
  char buf[BUFSIZE];
  int nread, nwritten;

  if ((fd_in = open(argv[1], O_RDONLY)) < 0) {
    perror("open");
    exit(1);
  }

  if ((fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644)) < 0) {
    perror("open");
    exit(1);
  }

  while ((nread = read(fd_in, buf, BUFSIZE)) > 0) {
    for (int i = 0; i < nread; i++) {
      unsigned char c = buf[i];
      if (c >= 0x20 && c <= 0x7e) {
        buf[i] = c;
      } else {
        buf[i] = '?';
      }
    }
    nwritten = write(fd_out, buf, nread);
    if (nwritten < 0) {
      perror("write");
      exit(1);
    }
  }

  if (nread < 0) {
    perror("read");
    exit(1);
  }

  close(fd_in);
  close(fd_out);

  return 0;
}