//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100
#define MAX_SENTENCE_LENGTH 100

// Array of positive words
char *positiveWords[] = {
  "good", "great", "excellent", "superb", "awesome",
  "fantastic", "marvelous", "wonderful", "terrific", "splendid",
  "nice", "beautiful", "lovely", "pretty", "handsome",
  "cute", "adorable", "charming", "delightful", "pleasing",
  "happy", "joyful", "merry", "cheerful", "elated",
  "excited", "thrilled", "delighted", "ecstatic", "overjoyed"
};

// Array of negative words
char *negativeWords[] = {
  "bad", "terrible", "horrible", "awful", "dreadful",
  "nasty", "disgusting", "repulsive", "sickening", "vile",
  "ugly", "unattractive", "plain", "ordinary", "dull",
  "boring", "tiresome", "tedious", "monotonous", "repetitive",
  "sad", "unhappy", "depressed", "melancholy", "gloomy",
  "pessimistic", "discouraged", "despairing", "hopeless", "miserable"
};

// Function to count the number of positive words in a sentence
int countPositiveWords(char *sentence) {
  int count = 0;
  char *word;

  // Tokenize the sentence into words
  word = strtok(sentence, " ");
  while (word != NULL) {
    // Check if the word is in the array of positive words
    for (int i = 0; i < sizeof(positiveWords) / sizeof(char *); i++) {
      if (strcmp(word, positiveWords[i]) == 0) {
        count++;
      }
    }

    // Get the next word
    word = strtok(NULL, " ");
  }

  return count;
}

// Function to count the number of negative words in a sentence
int countNegativeWords(char *sentence) {
  int count = 0;
  char *word;

  // Tokenize the sentence into words
  word = strtok(sentence, " ");
  while (word != NULL) {
    // Check if the word is in the array of negative words
    for (int i = 0; i < sizeof(negativeWords) / sizeof(char *); i++) {
      if (strcmp(word, negativeWords[i]) == 0) {
        count++;
      }
    }

    // Get the next word
    word = strtok(NULL, " ");
  }

  return count;
}

// Function to analyze the sentiment of a sentence
int analyzeSentiment(char *sentence) {
  int positiveCount = countPositiveWords(sentence);
  int negativeCount = countNegativeWords(sentence);

  if (positiveCount > negativeCount) {
    return 1;  // Positive sentiment
  } else if (negativeCount > positiveCount) {
    return -1;  // Negative sentiment
  } else {
    return 0;  // Neutral sentiment
  }
}

int main() {
  // Get the input sentence from the user
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = analyzeSentiment(sentence);

  // Print the result
  if (sentiment == 1) {
    printf("The sentence has a positive sentiment.\n");
  } else if (sentiment == -1) {
    printf("The sentence has a negative sentiment.\n");
  } else {
    printf("The sentence has a neutral sentiment.\n");
  }

  return 0;
}