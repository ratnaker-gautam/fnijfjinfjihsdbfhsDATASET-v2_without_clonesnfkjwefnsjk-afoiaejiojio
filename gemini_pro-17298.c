//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove stop words
void removeStopWords(char *s) {
  // Array of stop words
  char stopWords[][10] = {"a", "an", "the", "and", "or", "but", "to", "of", "in",
                          "from"};
  // Initialize a new string to store the result
  char result[strlen(s)];
  // Initialize a pointer to the result string
  char *p = result;
  // Iterate over the input string
  for (char *i = s; *i != '\0'; i++) {
    // If the current character is not a stop word, add it to the result string
    int found = 0;
    for (int j = 0; j < 10; j++) {
      if (strcmp(stopWords[j], i) == 0) {
        found = 1;
        break;
      }
    }
    if (!found) {
      *p++ = *i;
    }
  }
  // Terminate the result string
  *p = '\0';
  // Copy the result string back to the input string
  strcpy(s, result);
}

// Function to summarize text
void summarizeText(char *s) {
  // Remove stop words from the text
  removeStopWords(s);
  // Tokenize the text into an array of words
  char *words[100];
  int numWords = 0;
  char *token = strtok(s, " ");
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, " ");
  }
  // Find the most frequent word
  char mostFrequentWord[10];
  int maxFrequency = 0;
  for (int i = 0; i < numWords; i++) {
    int frequency = 0;
    for (int j = 0; j < numWords; j++) {
      if (strcmp(words[i], words[j]) == 0) {
        frequency++;
      }
    }
    if (frequency > maxFrequency) {
      maxFrequency = frequency;
      strcpy(mostFrequentWord, words[i]);
    }
  }
  // Find the longest word
  char longestWord[100];
  int maxWordLength = 0;
  for (int i = 0; i < numWords; i++) {
    int wordLength = strlen(words[i]);
    if (wordLength > maxWordLength) {
      maxWordLength = wordLength;
      strcpy(longestWord, words[i]);
    }
  }
  // Print the summary
  printf("Summary: The most frequent word is '%s', and the longest word is '%s'.",
         mostFrequentWord, longestWord);
}

int main() {
  char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps";
  summarizeText(text);
  return 0;
}