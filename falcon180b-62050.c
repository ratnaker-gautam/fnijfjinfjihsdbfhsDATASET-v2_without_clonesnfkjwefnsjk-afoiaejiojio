//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum sentence length
#define MAX_SENTENCE_LENGTH 100

// Define the number of words to analyze
#define NUM_WORDS_TO_ANALYZE 5

// Define the list of positive words
char* positive_words[] = {"happy", "joyful", "pleased", "delighted", "ecstatic"};

// Define the list of negative words
char* negative_words[] = {"sad", "unhappy", "displeased", "angry", "upset"};

// Function to count the number of words in a sentence
int count_words(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to analyze the sentiment of a sentence
int analyze_sentiment(char* sentence) {
    int positive_count = 0;
    int negative_count = 0;
    int word_count = count_words(sentence);
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        for (int i = 0; i < NUM_WORDS_TO_ANALYZE; i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                positive_count++;
                break;
            } else if (strcmp(word, negative_words[i]) == 0) {
                negative_count++;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    if (positive_count > negative_count) {
        return 1; // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

// Main function
int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence to analyze: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int sentiment = analyze_sentiment(sentence);
    if (sentiment == 1) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }
    return 0;
}