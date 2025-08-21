//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 50

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 100

// Define the maximum number of sentences in a paragraph
#define MAX_PARAGRAPH_LENGTH 1000

// Define the number of sentiment scores
#define NUM_SENTIMENT_SCORES 5

// Define the sentiment scores
const char *sentiment_scores[] = {"Very negative", "Negative", "Neutral", "Positive", "Very positive"};

// Define the word list
const char *word_list[] = {"bad", "terrible", "awful", "horrible", "disgusting", "unhappy", "sad", "depressed", "bored", "lonely", "good", "great", "awesome", "excellent", "superb", "happy", "joyful", "excited", "energetic", "motivated"};

// Define the function to get the sentiment score of a word
int get_sentiment_score(const char *word) {
  for (int i = 0; i < NUM_SENTIMENT_SCORES; i++) {
    if (strcmp(word, word_list[i]) == 0) {
      return i;
    }
  }

  return -1;
}

// Define the function to get the sentiment score of a sentence
int get_sentence_sentiment_score(const char *sentence) {
  // Initialize the sentiment score to 0
  int sentiment_score = 0;

  // Split the sentence into words
  char *words[MAX_SENTENCE_LENGTH];
  int num_words = 0;
  char *word = strtok(sentence, " ");
  while (word != NULL) {
    words[num_words++] = word;
    word = strtok(NULL, " ");
  }

  // Get the sentiment score of each word
  for (int i = 0; i < num_words; i++) {
    int word_sentiment_score = get_sentiment_score(words[i]);

    // If the word has a sentiment score, add it to the sentence sentiment score
    if (word_sentiment_score != -1) {
      sentiment_score += word_sentiment_score;
    }
  }

  // Return the sentence sentiment score
  return sentiment_score;
}

// Define the function to get the sentiment score of a paragraph
int get_paragraph_sentiment_score(const char *paragraph) {
  // Initialize the paragraph sentiment score to 0
  int paragraph_sentiment_score = 0;

  // Split the paragraph into sentences
  char *sentences[MAX_PARAGRAPH_LENGTH];
  int num_sentences = 0;
  char *sentence = strtok(paragraph, ".");
  while (sentence != NULL) {
    sentences[num_sentences++] = sentence;
    sentence = strtok(NULL, ".");
  }

  // Get the sentiment score of each sentence
  for (int i = 0; i < num_sentences; i++) {
    int sentence_sentiment_score = get_sentence_sentiment_score(sentences[i]);

    // Add the sentence sentiment score to the paragraph sentiment score
    paragraph_sentiment_score += sentence_sentiment_score;
  }

  // Return the paragraph sentiment score
  return paragraph_sentiment_score;
}

// Define the main function
int main() {
  // Get the input text
  char *text = "I am very happy today. I am excited to go to work. I am motivated to do my best.";

  // Get the paragraph sentiment score
  int paragraph_sentiment_score = get_paragraph_sentiment_score(text);

  // Print the paragraph sentiment score
  printf("The paragraph sentiment score is %d\n", paragraph_sentiment_score);

  // Return 0
  return 0;
}