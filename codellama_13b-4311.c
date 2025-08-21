//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
// Sentiment Analysis Tool in a Romeo and Juliet style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the words and their sentiment
struct WordSentiment {
    char word[50];
    int sentiment;
};

// Array of words and their sentiment
struct WordSentiment words[] = {
    {"love", 1},
    {"hate", -1},
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"peaceful", 1},
    {"war", -1},
    {"fight", -1},
    {"joy", 1},
    {"sorrow", -1},
    {"pain", -1},
};

// Function to get the sentiment of a word
int getSentiment(char *word) {
    for (int i = 0; i < sizeof(words) / sizeof(struct WordSentiment); i++) {
        if (strcmp(words[i].word, word) == 0) {
            return words[i].sentiment;
        }
    }
    return 0;
}

// Main function
int main() {
    char text[100];
    int sentiment = 0;

    // Get the text to analyze
    printf("Enter the text to analyze: ");
    fgets(text, 100, stdin);

    // Split the text into individual words
    char *word = strtok(text, " ");
    while (word != NULL) {
        // Get the sentiment of the word
        sentiment += getSentiment(word);

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Print the sentiment
    if (sentiment > 0) {
        printf("The text is positive with a sentiment of %d.\n", sentiment);
    } else if (sentiment < 0) {
        printf("The text is negative with a sentiment of %d.\n", sentiment);
    } else {
        printf("The text has no sentiment.\n");
    }

    return 0;
}