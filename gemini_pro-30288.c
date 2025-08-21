//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <string.h>

int main() {
  char text[] = "This is a sample text for processing";
  int len = strlen(text);

  // Replace all occurrences of 'a' with 'z'
  for (int i = 0; i < len; i++) {
    if (text[i] == 'a') {
      text[i] = 'z';
    }
  }

  // Print the modified text
  printf("Modified text: %s\n", text);

  // Extract all words from the text
  char words[100][100];
  int word_count = 0;
  char *token = strtok(text, " ");
  while (token != NULL) {
    strcpy(words[word_count++], token);
    token = strtok(NULL, " ");
  }

  // Print the extracted words
  printf("Extracted words:\n");
  for (int i = 0; i < word_count; i++) {
    printf("%s\n", words[i]);
  }

  // Count the occurrences of each word
  int word_counts[100];
  for (int i = 0; i < word_count; i++) {
    word_counts[i] = 0;
  }
  for (int i = 0; i < word_count; i++) {
    for (int j = 0; j < word_count; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        word_counts[i]++;
      }
    }
  }

  // Print the word counts
  printf("Word counts:\n");
  for (int i = 0; i < word_count; i++) {
    printf("%s: %d\n", words[i], word_counts[i]);
  }

  return 0;
}