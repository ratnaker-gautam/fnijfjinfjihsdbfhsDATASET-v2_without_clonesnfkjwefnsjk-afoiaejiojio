//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char text[MAX_BUFFER_SIZE];
  char summary[MAX_BUFFER_SIZE];
  int text_length, summary_length;
  FILE *fp;

  // Open text file
  fp = fopen("text.txt", "r");
  if (fp == NULL) {
    return EXIT_FAILURE;
  }

  // Read text from file
  text_length = readText(text, fp);

  // Summarize text
  summary_length = summarizeText(text, summary, text_length);

  // Print summary
  printf("Summary:\n");
  printf("%s", summary);

  // Close file
  fclose(fp);

  return EXIT_SUCCESS;
}

int readText(char *text, FILE *fp) {
  int i = 0;
  char ch;

  while ((ch = fgetc(fp)) != EOF) {
    text[i++] = ch;
  }

  text[i] = '\0';

  return i;
}

int summarizeText(char *text, char *summary, int text_length) {
  int i, j, k = 0;
  char word[MAX_BUFFER_SIZE];

  // Extract words from text
  for (i = 0; i < text_length; i++) {
    word[k++] = text[i];
    if (text[i + 1] == ' ' || text[i + 1] == '\n' || text[i + 1] == '\0') {
      word[k] = '\0';
      k = 0;
    }
  }

  // Create summary
  for (i = 0; i < k; i++) {
    summary[i] = word[i];
  }

  summary[i] = '\0';

  return i;
}