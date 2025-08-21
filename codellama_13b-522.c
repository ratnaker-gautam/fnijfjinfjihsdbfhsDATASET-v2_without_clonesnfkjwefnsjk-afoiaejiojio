//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 100
#define MAX_WORD_LEN 50

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <file_name>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (!fp) {
    printf("Error opening file: %s\n", argv[1]);
    return 1;
  }

  char line[MAX_LINE_LEN];
  char word[MAX_WORD_LEN];
  int line_num = 1;
  int word_count = 0;

  while (fgets(line, sizeof(line), fp)) {
    char *p = line;
    while (*p) {
      if (isspace(*p)) {
        ++p;
        continue;
      }

      char *q = p;
      while (!isspace(*q) && *q != '\0') {
        ++q;
      }

      int len = q - p;
      if (len > MAX_WORD_LEN) {
        len = MAX_WORD_LEN;
      }

      strncpy(word, p, len);
      word[len] = '\0';
      printf("%d: %s\n", line_num, word);

      p = q;
      ++word_count;
    }

    ++line_num;
  }

  printf("Word count: %d\n", word_count);

  fclose(fp);

  return 0;
}