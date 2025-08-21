//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: all-encompassing
// Sentiment Analysis Tool in C
// -----------------------------

#include <stdio.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100

// Structure to represent a sentiment
typedef struct {
  int score; // Score of the sentiment
  char* word; // Word associated with the sentiment
} Sentiment;

// Array of sentiments
Sentiment sentiments[] = {
  { 1, "happy" },
  { 1, "good" },
  { 0, "bad" },
  { -1, "sad" },
};

// Function to get the sentiment of a sentence
int getSentiment(char* sentence) {
  int score = 0;
  char* word;

  // Split the sentence into individual words
  word = strtok(sentence, " ");

  while (word != NULL) {
    // Check if the word is a sentiment
    for (int i = 0; i < sizeof(sentiments) / sizeof(Sentiment); i++) {
      if (strcmp(word, sentiments[i].word) == 0) {
        score += sentiments[i].score;
        break;
      }
    }

    // Get the next word
    word = strtok(NULL, " ");
  }

  return score;
}

int main() {
  // Declare a sentence
  char sentence[MAX_SENTENCE_LENGTH];

  // Ask the user to input a sentence
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Get the sentiment of the sentence
  int sentiment = getSentiment(sentence);

  // Print the sentiment
  if (sentiment > 0) {
    printf("The sentiment of the sentence is positive.\n");
  } else if (sentiment < 0) {
    printf("The sentiment of the sentence is negative.\n");
  } else {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}