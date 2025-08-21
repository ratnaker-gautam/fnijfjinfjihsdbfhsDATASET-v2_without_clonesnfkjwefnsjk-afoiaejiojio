//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a sentence
#define MAX_SENTENCE_LENGTH 1024

// Define the number of sentiment scores
#define NUM_SENTIMENT_SCORES 3

// Define the sentiment scores
#define POSITIVE_SCORE 1
#define NEUTRAL_SCORE 0
#define NEGATIVE_SCORE -1

// Define the list of positive words
const char *positive_words[] = {
    "good", "great", "excellent", "superb", "awesome",
    "fantastic", "wonderful", "marvelous", "lovely", "beautiful",
    "happy", "joyful", "cheerful", "optimistic", "hopeful",
    "excited", "thrilled", "delighted", "pleased", "satisfied",
    "thankful", "grateful", "appreciative", "lucky", "fortunate"
};

// Define the number of positive words
#define NUM_POSITIVE_WORDS (sizeof(positive_words) / sizeof(char *))

// Define the list of negative words
const char *negative_words[] = {
    "bad", "terrible", "horrible", "awful", "dreadful",
    "miserable", "unhappy", "sad", "depressed", "despair",
    "angry", "mad", "furious", "rage", "hate",
    "jealous", "envious", "resentful", "bitter", "disgusted",
    "uncomfortable", "awkward", "embarrassed", "ashamed", "guilty"
};

// Define the number of negative words
#define NUM_NEGATIVE_WORDS (sizeof(negative_words) / sizeof(char *))

// Calculate the sentiment score of a sentence
int calculate_sentiment_score(char *sentence) {
    // Convert the sentence to lowercase
    for (int i = 0; sentence[i] != '\0'; i++) {
        sentence[i] = tolower(sentence[i]);
    }

    // Initialize the sentiment score
    int sentiment_score = NEUTRAL_SCORE;

    // Iterate over the words in the sentence
    char *word = strtok(sentence, " ");
    while (word != NULL) {
        // Check if the word is a positive word
        for (int i = 0; i < NUM_POSITIVE_WORDS; i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                sentiment_score += POSITIVE_SCORE;
                break;
            }
        }

        // Check if the word is a negative word
        for (int i = 0; i < NUM_NEGATIVE_WORDS; i++) {
            if (strcmp(word, negative_words[i]) == 0) {
                sentiment_score += NEGATIVE_SCORE;
                break;
            }
        }

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Return the sentiment score
    return sentiment_score;
}

// Print the sentiment score of a sentence
void print_sentiment_score(char *sentence, int sentiment_score) {
    printf("Sentence: %s\n", sentence);
    printf("Sentiment score: %d\n", sentiment_score);
    if (sentiment_score > 0) {
        printf("Sentiment: positive\n");
    } else if (sentiment_score < 0) {
        printf("Sentiment: negative\n");
    } else {
        printf("Sentiment: neutral\n");
    }
}

// Main function
int main() {
    // Get the sentence from the user
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Calculate the sentiment score of the sentence
    int sentiment_score = calculate_sentiment_score(sentence);

    // Print the sentiment score of the sentence
    print_sentiment_score(sentence, sentiment_score);

    return 0;
}