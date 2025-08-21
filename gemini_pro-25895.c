//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: complex
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 4096

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *f = fopen(argv[1], "r");
  if (!f) {
    perror(argv[1]);
    return EXIT_FAILURE;
  }

  size_t line_count = 0;
  size_t word_count = 0;
  size_t char_count = 0;

  char buf[BUF_SIZE];
  while (fgets(buf, BUF_SIZE, f)) {
    char *ptr = buf;

    while (*ptr) {
      if (*ptr == '\n') {
        line_count++;
        ptr++;
      } else if (*ptr == ' ' || *ptr == '\t') {
        ptr++;
      } else {
        word_count++;
        while (*ptr && *ptr != '\n' && *ptr != ' ' && *ptr != '\t') {
          char_count++;
          ptr++;
        }
      }
    }
  }

  fclose(f);

  printf("Line count: %lu\n", line_count);
  printf("Word count: %lu\n", word_count);
  printf("Character count: %lu\n", char_count);

  return EXIT_SUCCESS;
}