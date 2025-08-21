//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100

typedef enum {
  POSITIVE,
  NEGATIVE,
  NEUTRAL
} Sentiment;

int analyze_sentence_recursively(const char *sentence, int start, int end, Sentiment *sentiment) {
  if (start >= end) {
    // Reached the end of the sentence.
    return 0;
  }

  // Split the sentence into two halves.
  int mid = (start + end) / 2;

  // Analyze the first half of the sentence recursively.
  Sentiment first_half_sentiment;
  int first_half_result = analyze_sentence_recursively(sentence, start, mid, &first_half_sentiment);

  // Analyze the second half of the sentence recursively.
  Sentiment second_half_sentiment;
  int second_half_result = analyze_sentence_recursively(sentence, mid + 1, end, &second_half_sentiment);

  // Combine the results of the two halves.
  if (first_half_result == 0 && second_half_result == 0) {
    // Both halves have been analyzed successfully.
    *sentiment = first_half_sentiment == second_half_sentiment ? first_half_sentiment : NEUTRAL;
    return 0;
  } else {
    // An error occurred while analyzing one of the halves.
    return -1;
  }
}

int main() {
  // Get the sentence to be analyzed from the user.
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence to be analyzed: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Remove the newline character from the end of the sentence.
  sentence[strcspn(sentence, "\n")] = '\0';

  // Analyze the sentence.
  Sentiment sentiment;
  int result = analyze_sentence_recursively(sentence, 0, strlen(sentence) - 1, &sentiment);

  // Print the result.
  if (result == 0) {
    printf("The sentence is %s.\n", sentiment == POSITIVE ? "positive" : sentiment == NEGATIVE ? "negative" : "neutral");
  } else {
    printf("An error occurred while analyzing the sentence.\n");
  }

  return 0;
}