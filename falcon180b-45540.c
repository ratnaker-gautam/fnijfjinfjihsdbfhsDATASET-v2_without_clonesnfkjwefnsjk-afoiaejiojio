//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000
#define MAX_WORDS 1000
#define MAX_LINES 1000

char *words[MAX_WORDS];
int num_words;

int main(int argc, char *argv[]) {
  FILE *fp;
  char line[MAX_LEN];
  char *ptr;
  int i, j;

  if (argc!= 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error: could not open file '%s'\n", argv[1]);
    exit(1);
  }

  num_words = 0;
  while (fgets(line, MAX_LEN, fp)!= NULL) {
    ptr = line;
    while ((ptr = strtok(ptr, " \t\n\r\f\v"))!= NULL) {
      if (num_words >= MAX_WORDS) {
        printf("Error: too many words (max %d)\n", MAX_WORDS);
        exit(1);
      }
      words[num_words++] = strdup(ptr);
    }
  }
  fclose(fp);

  printf("Movie rating system\n");
  printf("--------------------\n");

  for (i = 0; i < num_words; i++) {
    if (isdigit(words[i][0])) {
      printf("Rating: %s\n", words[i]);
    } else {
      for (j = i + 1; j < num_words; j++) {
        if (isdigit(words[j][0])) {
          printf("Title: %s\n", words[i]);
          printf("Rating: %s\n", words[j]);
          break;
        }
      }
    }
  }

  for (i = 0; i < num_words; i++) {
    free(words[i]);
  }

  return 0;
}