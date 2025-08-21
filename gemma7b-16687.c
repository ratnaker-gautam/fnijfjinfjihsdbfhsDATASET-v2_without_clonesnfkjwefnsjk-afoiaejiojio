//Gemma-7B DATASET v1.0 Category: Data mining ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract features from a text document
int extractFeatures(char *text) {
  // Convert text to lowercase
  char *lowerText = malloc(strlen(text) + 1);
  strcpy(lowerText, text);
  text = lowerText;

  // Extract words and create a word list
  char *words = strtok(text, " ");
  int wordCount = 0;
  while (words) {
    wordCount++;
    words = strtok(NULL, " ");
  }

  // Extract sentences and create a sentence list
  char *sentences = strsep(text, ".");
  int sentenceCount = 0;
  while (sentences) {
    sentenceCount++;
    sentences = strsep(NULL, ".");
  }

  // Calculate the average sentence length
  int averageSentenceLength = sentenceCount ? sentenceCount : 1;

  // Calculate the word-sentence ratio
  int wordSentenceRatio = wordCount / averageSentenceLength;

  // Free memory
  free(lowerText);

  // Return features
  return wordCount, sentenceCount, averageSentenceLength, wordSentenceRatio;
}

int main() {
  // Text document
  char text[] = "This is a text document. It has many sentences and words. The average sentence length is long. The word-sentence ratio is high.";

  // Extract features
  int features = extractFeatures(text);

  // Print features
  printf("Word count: %d\n", features);
  printf("Sentence count: %d\n", features);
  printf("Average sentence length: %d\n", features);
  printf("Word-sentence ratio: %d\n", features);

  return 0;
}