//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to remove duplicate words from a string
char *removeDuplicateWords(char *str) {
  char *result = malloc(strlen(str) + 1);
  int i, j, k;
  char *words[MAX_LENGTH];
  char *ptr = strtok(str, " ");
  int count = 0;

  while (ptr != NULL) {
    words[count++] = ptr;
    ptr = strtok(NULL, " ");
  }

  for (i = 0; i < count; i++) {
    for (j = i + 1; j < count; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        for (k = j; k < count; k++) {
          words[k] = words[k + 1];
        }
        count--;
        j--;
      }
    }
  }

  for (i = 0; i < count; i++) {
    strcat(result, words[i]);
    strcat(result, " ");
  }

  return result;
}

// Function to summarize a text
char *summarizeText(char *text, int summaryLength) {
  char *result = malloc(summaryLength + 1);
  char *sentences[MAX_LENGTH];
  char *ptr = strtok(text, ".");
  int count = 0;

  while (ptr != NULL) {
    sentences[count++] = ptr;
    ptr = strtok(NULL, ".");
  }

  for (int i = 0; i < count; i++) {
    sentences[i] = removeDuplicateWords(sentences[i]);
  }

  for (int i = 0; i < count; i++) {
    if (strlen(result) + strlen(sentences[i]) <= summaryLength) {
      strcat(result, sentences[i]);
      strcat(result, ". ");
    }
  }

  return result;
}

int main() {
  char text[] = "This is a sample text to be summarized. It contains multiple sentences and words. We will summarize this text to a shorter version while preserving its key points and meaning.";
  int summaryLength = 50;
  char *summary = summarizeText(text, summaryLength);

  printf("Original Text:\n%s\n", text);
  printf("\nSummary (%d characters):\n%s\n", summaryLength, summary);

  return 0;
}