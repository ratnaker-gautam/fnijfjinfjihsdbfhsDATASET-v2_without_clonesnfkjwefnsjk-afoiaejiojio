//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char **argv) {
  char buf[BUFSIZE];
  int len;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    exit(1);
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  len = fread(buf, 1, BUFSIZE, fp);
  if (len == -1) {
    perror("fread");
    exit(1);
  }

  buf[len] = '\0';

  char *start = buf;
  char *end = buf + len;

  while (start < end) {
    while (start < end && *start == ' ') {
      start++;
    }

    if (start < end) {
      char *tmp = start;

      while (tmp < end && *tmp != ' ') {
        tmp++;
      }

      if (tmp < end) {
        *tmp = '\0';
        printf("%s\n", start);
        start = tmp + 1;
      } else {
        printf("%s\n", start);
        start = end;
      }
    }
  }

  fclose(fp);

  return 0;
}