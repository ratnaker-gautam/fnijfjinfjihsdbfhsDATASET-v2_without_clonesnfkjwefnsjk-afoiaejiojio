//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char text[MAX_BUFFER_SIZE];
  char summary[MAX_BUFFER_SIZE];
  int text_length, summary_length, i, j, k;
  FILE *fp;

  // Open the text file
  fp = fopen("text.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Read the text file
  text_length = read_text(text, fp);

  // Summarize the text
  summary_length = summarize(summary, text, text_length);

  // Print the summary
  printf("Summary:\n");
  for (i = 0; i < summary_length; i++) {
    printf("%c", summary[i]);
  }

  fclose(fp);
  return 0;
}

int read_text(char *text, FILE *fp) {
  int i = 0;
  char ch;

  while ((ch = fgetc(fp)) != EOF) {
    text[i++] = ch;
  }

  text[i] = '\0';

  return i;
}

int summarize(char *summary, char *text, int text_length) {
  int i, j, k, summary_length = 0;
  char **words = malloc(text_length);

  // Tokenize the text
  tokenize(words, text);

  // Count the frequency of each word
  for (i = 0; i < text_length; i++) {
    for (j = 0; j < summary_length; j++) {
      if (words[i] == words[j]) {
        words[i] = '\0';
      }
    }
  }

  // Create the summary
  for (k = 0; words[k] != '\0'; k++) {
    summary[summary_length++] = words[k];
  }

  free(words);

  return summary_length;
}

void tokenize(char **words, char *text) {
  int i = 0, j = 0, k = 0;
  char *word = malloc(MAX_BUFFER_SIZE);

  word[0] = '\0';

  while (text[i] != '\0') {
    if (text[i] == ' ' || text[i] == '\n' || text[i] == '\t') {
      words[k++] = word;
      word[0] = '\0';
    } else {
      word[j++] = text[i];
    }
    i++;
  }

  words[k] = word;

  free(word);
}