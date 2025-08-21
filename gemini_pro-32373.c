//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1024

// Declare the sentiment analysis function
int analyze_sentiment(char *sentence);

// Main function
int main() {
    // Get the user's input
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment = analyze_sentiment(sentence);

    // Print the sentiment of the sentence
    if (sentiment == 1) {
        printf("The sentence is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentence is negative.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}

// Sentiment analysis function
int analyze_sentiment(char *sentence) {
    // Create a dictionary of positive and negative words
    char *positive_words[] = {"good", "great", "awesome", "fantastic", "superb"};
    char *negative_words[] = {"bad", "terrible", "horrible", "awful", "dreadful"};

    // Count the number of positive and negative words in the sentence
    int positive_count = 0;
    int negative_count = 0;
    for (int i = 0; i < strlen(sentence); i++) {
        for (int j = 0; j < sizeof(positive_words) / sizeof(char *); j++) {
            if (strstr(sentence, positive_words[j]) != NULL) {
                positive_count++;
            }
        }
        for (int j = 0; j < sizeof(negative_words) / sizeof(char *); j++) {
            if (strstr(sentence, negative_words[j]) != NULL) {
                negative_count++;
            }
        }
    }

    // Determine the sentiment of the sentence
    int sentiment;
    if (positive_count > negative_count) {
        sentiment = 1;
    } else if (negative_count > positive_count) {
        sentiment = -1;
    } else {
        sentiment = 0;
    }

    return sentiment;
}