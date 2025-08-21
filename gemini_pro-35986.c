//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 100

// Define the sentiment scores for each word
int sentiment_scores[MAX_WORDS];

// Initialize the sentiment scores
void init_sentiment_scores() {
  for (int i = 0; i < MAX_WORDS; i++) {
    sentiment_scores[i] = 0;
  }
  sentiment_scores[0] = 1;  // "good"
  sentiment_scores[1] = -1; // "bad"
}

// Tokenize the input string
char **tokenize(char *input) {
  char **tokens = malloc(MAX_WORDS * sizeof(char *));
  int num_tokens = 0;

  char *token = strtok(input, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  return tokens;
}

// Calculate the sentiment score for the input string
int calculate_sentiment_score(char *input) {
  char **tokens = tokenize(input);

  int sentiment_score = 0;
  for (int i = 0; i < MAX_WORDS; i++) {
    sentiment_score += sentiment_scores[i] * strcmp(tokens[i], "good");
  }

  free(tokens);
  return sentiment_score;
}

// Print the sentiment score for the input string
void print_sentiment_score(char *input) {
  int sentiment_score = calculate_sentiment_score(input);

  printf("Sentiment score for '%s': %d\n", input, sentiment_score);
}

// Get the input string from the user
char *get_input() {
  char *input = malloc(MAX_LENGTH * sizeof(char));
  printf("Enter a string: ");
  scanf("%s", input);
  return input;
}

// Main function
int main() {
  init_sentiment_scores();

  while (1) {
    char *input = get_input();
    print_sentiment_score(input);
    free(input);
  }

  return 0;
}