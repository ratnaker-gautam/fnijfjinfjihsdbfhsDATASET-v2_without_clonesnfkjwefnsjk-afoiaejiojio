//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char text[MAX_BUFFER_SIZE];
  char summary[MAX_BUFFER_SIZE];
  int text_length, summary_length;

  // Get the text to summarize
  printf("Enter text: ");
  fgets(text, MAX_BUFFER_SIZE, stdin);

  // Calculate the text length
  text_length = strlen(text);

  // Calculate the summary length
  summary_length = text_length / 3;

  // Summarize the text
  summary_length = summarizeText(text, summary, summary_length);

  // Print the summary
  printf("Summary: \n");
  printf("%s", summary);

  return 0;
}

int summarizeText(char *text, char *summary, int summary_length) {
  int i, j, k;
  char *words[MAX_BUFFER_SIZE];
  int word_count = 0;

  // Split the text into words
  words[word_count++] = strtok(text, " ");
  while (words[word_count - 1] != NULL) {
    words[word_count++] = strtok(NULL, " ");
  }

  // Create the summary
  summary[0] = '\0';
  for (i = 0; i < summary_length && words[i] != NULL; i++) {
    for (j = 0; j < word_count && words[j] != NULL; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        break;
      }
    }
    if (words[j] == NULL) {
      strcat(summary, words[i]);
      strcat(summary, " ");
    }
  }

  return summary_length;
}