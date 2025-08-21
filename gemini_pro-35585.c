//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
// Inquisitive Sentiment Analysis Tool

// Let's embark on a linguistic adventure, delving into the depths of text to uncover its emotional undercurrents.
// Prepare your lexicons, for we shall explore the sentiments hidden within words.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define our dictionary of sentiments
typedef struct Sentiment {
    char *word;
    int polarity; // -1: negative, 0: neutral, 1: positive
} Sentiment;

// Initialize our dictionary with a few common words
Sentiment dictionary[] = {
    { "good", 1 },
    { "bad", -1 },
    { "love", 1 },
    { "hate", -1 },
    { "happy", 1 },
    { "sad", -1 }
};

// Analyze the sentiment of a given text
int analyzeSentiment(char *text) {
    int sentiment = 0; // Overall sentiment of the text
    char *token; // Current word being analyzed

    // Tokenize the text into words
    token = strtok(text, " ");
    while (token != NULL) {
        // Check if the word is in our dictionary
        for (int i = 0; i < sizeof(dictionary) / sizeof(Sentiment); i++) {
            if (strcmp(token, dictionary[i].word) == 0) {
                // Adjust the overall sentiment based on the word's polarity
                sentiment += dictionary[i].polarity;
            }
        }

        // Move to the next word
        token = strtok(NULL, " ");
    }

    return sentiment;
}

int main() {
    // Let's analyze the sentiment of a few sentences
    char sentence1[] = "I love this movie!";
    char sentence2[] = "This product is terrible.";
    char sentence3[] = "I'm feeling so happy today.";

    // Invoke our sentiment analysis function for each sentence
    printf("Sentiment of '%s': %d\n", sentence1, analyzeSentiment(sentence1));
    printf("Sentiment of '%s': %d\n", sentence2, analyzeSentiment(sentence2));
    printf("Sentiment of '%s': %d\n", sentence3, analyzeSentiment(sentence3));

    return 0;
}