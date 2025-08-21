//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024

int main() {
  // Ask the user for the text they want to summarize.
  printf("Enter the text you want to summarize:\n");
  char text[MAX_LENGTH];
  fgets(text, MAX_LENGTH, stdin);

  // Remove any leading or trailing whitespace from the text.
  int length = strlen(text);
  while (length > 0 && (text[length-1] == '\n' || text[length-1] == ' ')) {
    text[length-1] = '\0';
    length--;
  }

  // Split the text into sentences.
  char *sentences[MAX_LENGTH];
  int num_sentences = 0;
  char *sentence = strtok(text, ".");
  while (sentence != NULL) {
    sentences[num_sentences++] = sentence;
    sentence = strtok(NULL, ".");
  }

  // Calculate the importance of each sentence.
  int importance[MAX_LENGTH];
  for (int i = 0; i < num_sentences; i++) {
    importance[i] = 0;
    char *word = strtok(sentences[i], " ");
    while (word != NULL) {
      if (strlen(word) > 3) {
        importance[i]++;
      }
      word = strtok(NULL, " ");
    }
  }

  // Sort the sentences by importance.
  for (int i = 0; i < num_sentences - 1; i++) {
    for (int j = i + 1; j < num_sentences; j++) {
      if (importance[i] < importance[j]) {
        int temp = importance[i];
        importance[i] = importance[j];
        importance[j] = temp;
        char *temp2 = sentences[i];
        sentences[i] = sentences[j];
        sentences[j] = temp2;
      }
    }
  }

  // Generate the summary.
  int summary_length = 0;
  char summary[MAX_LENGTH];
  for (int i = 0; i < num_sentences; i++) {
    if (summary_length + strlen(sentences[i]) + 1 < MAX_LENGTH) {
      strcat(summary, sentences[i]);
      strcat(summary, ". ");
      summary_length += strlen(sentences[i]) + 2;
    }
  }

  // Print the summary.
  printf("Summary:\n%s\n", summary);

  return 0;
}