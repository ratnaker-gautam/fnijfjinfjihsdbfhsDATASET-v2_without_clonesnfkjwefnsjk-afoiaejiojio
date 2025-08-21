//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to summarize a text
char* summarize(char* text) {
  // Check if the text is empty
  if (text == NULL || strlen(text) == 0) {
    return NULL;
  }

  // Remove all the punctuation from the text
  char* temp = text;
  while (*temp) {
    if (*temp == '.' || *temp == ',' || *temp == '!' || *temp == '?' || *temp == ';' || *temp == ':') {
      *temp = ' ';
    }
    temp++;
  }

  // Tokenize the text into words
  char** words = NULL;
  int num_words = 0;
  char* token = strtok(text, " ");
  while (token) {
    words = realloc(words, (num_words + 1) * sizeof(char*));
    words[num_words] = token;
    num_words++;
    token = strtok(NULL, " ");
  }

  // Count the frequency of each word
  int* counts = calloc(num_words, sizeof(int));
  for (int i = 0; i < num_words; i++) {
    for (int j = 0; j < num_words; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        counts[i]++;
      }
    }
  }

  // Find the most frequent word
  int max_count = 0;
  int max_index = -1;
  for (int i = 0; i < num_words; i++) {
    if (counts[i] > max_count) {
      max_count = counts[i];
      max_index = i;
    }
  }

  // Return the most frequent word
  return strdup(words[max_index]);
}

// Main function
int main() {
  // Get the text from the user
  char* text = NULL;
  size_t len = 0;
  printf("Enter the text you want to summarize: ");
  getline(&text, &len, stdin);

  // Summarize the text
  char* summary = summarize(text);

  // Print the summary
  printf("Summary: %s\n", summary);

  // Free the memory allocated for the text and the summary
  free(text);
  free(summary);

  return 0;
}