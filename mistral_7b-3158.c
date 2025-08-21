//MISTRAL-7B DATASET v1.0 Category: Antivirus scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SUSPICIOUS_SIGNATURE "XXXBADXXX"

void die(const char *msg) {
  perror(msg);
  exit(1);
}

int main() {
  char *path, *buf, *p;
  int fd, len, signature_len = strlen(SUSPICIOUS_SIGNATURE);

  printf("Curious Antivirus Scanner v1.0.0\n");
  printf("Scan mode activated...\n");

  path = mmap(NULL, 1024, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
  if (path == MAP_FAILED) die("mmap");

  while (1) {
    printf("Enter file path to scan (or type 'exit' to quit): ");
    scanf("%s", path);

    if (strcmp(path, "exit") == 0) {
      munmap(path, 1024);
      exit(0);
    }

    fd = open(path, O_RDONLY);
    if (fd < 0) {
      perror("open");
      continue;
    }

    len = lseek(fd, 0, SEEK_END);
    buf = mmap(NULL, len, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    if (buf == MAP_FAILED) die("mmap");

    p = buf;
    while (p < buf + len) {
      if (len - (p - buf) < signature_len) {
        goto next_file;
      }

      if (strcmp(p, SUSPICIOUS_SIGNATURE) == 0) {
        printf("Suspicious signature '%s' found in file '%s'\n", SUSPICIOUS_SIGNATURE, path);
        break;
      }

      p += 1;
    }

next_file:
    munmap(buf, len);
  }

  munmap(path, 1024);
}