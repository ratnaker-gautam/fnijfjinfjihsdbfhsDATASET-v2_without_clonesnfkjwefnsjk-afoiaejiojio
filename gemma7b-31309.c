//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char text[MAX_BUFFER_SIZE];
  char summary[MAX_BUFFER_SIZE];
  int text_length = 0;
  int summary_length = 0;

  // Get the text to be summarized
  printf("Enter text: ");
  fgets(text, MAX_BUFFER_SIZE, stdin);

  // Calculate the length of the text
  text_length = strlen(text);

  // Summarize the text
  summarize(text, summary, text_length);

  // Print the summary
  printf("Summary: %s", summary);

  return 0;
}

void summarize(char *text, char *summary, int text_length) {
  int i = 0;
  int j = 0;
  int summary_length = 0;

  // Allocate memory for the summary
  summary = malloc(text_length);

  // Iterate over the text and extract key words
  for (i = 0; i < text_length; i++) {
    // Check if the character is a letter or a number
    if (text[i] >= 'a' && text[i] <= 'z') {
      // Add the character to the summary
      summary[j] = text[i];
      j++;
    }
  }

  // Calculate the length of the summary
  summary_length = j;

  // Free the memory allocated for the summary
  free(summary);

  // Return the summary
  return summary;
}