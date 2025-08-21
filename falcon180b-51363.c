//Falcon-180B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

int main(int argc, char *argv[]) {
  FILE *inputFile;
  char line[1024];
  char *word;
  WordCount words[MAX_WORDS];
  int numWords = 0;
  int i, j;

  if (argc!= 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  inputFile = fopen(argv[1], "r");
  if (inputFile == NULL) {
    fprintf(stderr, "Error opening file %s\n", argv[1]);
    exit(1);
  }

  while (fgets(line, sizeof(line), inputFile)!= NULL) {
    numWords = 0;
    word = strtok(line, ",.?!;:-_\"'");
    while (word!= NULL) {
      if (numWords >= MAX_WORDS) {
        break;
      }
      for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
          word[i] = '\0';
        }
      }
      for (j = 0; j < numWords; j++) {
        if (strcmp(words[j].word, word) == 0) {
          words[j].count++;
          break;
        }
      }
      if (j == numWords) {
        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;
      }
      word = strtok(NULL, ",.?!;:-_\"'");
    }
  }

  fclose(inputFile);

  printf("Word\tCount\n");
  for (i = 0; i < numWords; i++) {
    printf("%s\t%d\n", words[i].word, words[i].count);
  }

  return 0;
}