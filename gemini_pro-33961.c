//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("fopen");
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    for (int i = 0; i < strlen(line); i++) {
      switch (line[i]) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
          // convert vowel to meow
          line[i] = 'm';
          break;
        case 'A':
        case 'E':
        case 'I':
        case 'O':
        case 'U':
          // convert vowel to MEOW
          line[i] = 'M';
          break;
        default:
          // leave consonant as is
          break;
      }
    }

    // print the translated line
    printf("%s", line);
  }

  fclose(fp);

  return 0;
}