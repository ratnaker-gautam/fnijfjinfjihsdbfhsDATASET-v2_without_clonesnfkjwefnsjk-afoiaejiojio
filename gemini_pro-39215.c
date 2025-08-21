//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

// Define the sentiment scores for each word
int sentiment_scores[MAX_WORDS];

// Initialize the sentiment scores
void init_sentiment_scores() {
  for (int i = 0; i < MAX_WORDS; i++) {
    sentiment_scores[i] = 0;
  }

  // Add some positive words with their scores
  sentiment_scores[0] = 1; // "good"
  sentiment_scores[1] = 2; // "great"
  sentiment_scores[2] = 3; // "excellent"
  sentiment_scores[3] = 4; // "awesome"
  sentiment_scores[4] = 5; // "superb"

  // Add some negative words with their scores
  sentiment_scores[5] = -1; // "bad"
  sentiment_scores[6] = -2; // "terrible"
  sentiment_scores[7] = -3; // "awful"
  sentiment_scores[8] = -4; // "horrible"
  sentiment_scores[9] = -5; // "disgusting"
}

// Tokenize the input text into words
char **tokenize_text(char *text) {
  char **words = malloc(MAX_WORDS * sizeof(char *));
  int num_words = 0;

  char *token = strtok(text, " ");
  while (token != NULL) {
    words[num_words] = malloc(MAX_WORD_LEN * sizeof(char));
    strcpy(words[num_words], token);
    num_words++;

    token = strtok(NULL, " ");
  }

  return words;
}

// Calculate the sentiment score of the input text
int calculate_sentiment_score(char **words, int num_words) {
  int sentiment_score = 0;

  for (int i = 0; i < num_words; i++) {
    // Convert the word to lowercase
    char *word = malloc(MAX_WORD_LEN * sizeof(char));
    strcpy(word, words[i]);
    for (int j = 0; j < strlen(word); j++) {
      word[j] = tolower(word[j]);
    }

    // Get the sentiment score for the word
    int score = sentiment_scores[atoi(word)];

    // Add the score to the total sentiment score
    sentiment_score += score;
  }

  return sentiment_score;
}

// Print the sentiment score
void print_sentiment_score(int sentiment_score) {
  if (sentiment_score > 0) {
    printf("The sentiment score is: Positive\n");
  } else if (sentiment_score < 0) {
    printf("The sentiment score is: Negative\n");
  } else {
    printf("The sentiment score is: Neutral\n");
  }
}

// Main function
int main() {
  // Initialize the sentiment scores
  init_sentiment_scores();

  // Get the input text from the user
  char *text = malloc(1000 * sizeof(char));
  printf("Enter your text: ");
  scanf("%s", text);

  // Tokenize the input text into words
  char **words = tokenize_text(text);

  // Calculate the sentiment score of the input text
  int sentiment_score = calculate_sentiment_score(words, strlen(words));

  // Print the sentiment score
  print_sentiment_score(sentiment_score);

  return 0;
}