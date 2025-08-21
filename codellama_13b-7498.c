//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
/*
 * Sentiment Analysis Tool
 *
 * This program takes in a string of text and returns the sentiment of the text.
 *
 * Usage:
 *
 * 1. Compile the code using a C compiler (e.g. gcc).
 * 2. Run the program and enter a string of text when prompted.
 * 3. The program will analyze the text and return the sentiment.
 */

#include <stdio.h>
#include <string.h>

// Define the possible sentiment values
enum Sentiment {
    NEGATIVE,
    NEUTRAL,
    POSITIVE
};

// Define the possible words and their sentiment values
struct Word {
    char* word;
    enum Sentiment sentiment;
};

// Define the dictionary of words and their sentiment values
struct Word dictionary[] = {
    { "happy", POSITIVE },
    { "sad", NEGATIVE },
    { "angry", NEGATIVE },
    { "hate", NEGATIVE },
    { "love", POSITIVE },
    { "like", POSITIVE },
    { "enjoy", POSITIVE },
    { "not", NEUTRAL },
    { "but", NEUTRAL },
    { "so", NEUTRAL },
    { "very", NEUTRAL }
};

// Function to check if a word is in the dictionary
int isWordInDictionary(char* word) {
    for (int i = 0; i < sizeof(dictionary) / sizeof(dictionary[0]); i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to get the sentiment of a word
enum Sentiment getSentiment(char* word) {
    if (isWordInDictionary(word)) {
        for (int i = 0; i < sizeof(dictionary) / sizeof(dictionary[0]); i++) {
            if (strcmp(word, dictionary[i].word) == 0) {
                return dictionary[i].sentiment;
            }
        }
    }
    return NEUTRAL;
}

// Function to get the sentiment of a string of text
enum Sentiment getSentimentOfText(char* text) {
    // Split the text into individual words
    char* words[strlen(text)];
    int wordCount = 0;
    char* word = strtok(text, " ");
    while (word != NULL) {
        words[wordCount++] = word;
        word = strtok(NULL, " ");
    }

    // Get the sentiment of each word
    enum Sentiment sentiment = NEUTRAL;
    for (int i = 0; i < wordCount; i++) {
        enum Sentiment wordSentiment = getSentiment(words[i]);
        if (wordSentiment == NEGATIVE) {
            sentiment = NEGATIVE;
            break;
        }
        else if (wordSentiment == POSITIVE) {
            sentiment = POSITIVE;
        }
    }

    return sentiment;
}

int main() {
    char text[100];

    // Get the text from the user
    printf("Enter some text: ");
    fgets(text, 100, stdin);

    // Get the sentiment of the text
    enum Sentiment sentiment = getSentimentOfText(text);

    // Print the sentiment of the text
    switch (sentiment) {
        case NEGATIVE:
            printf("Sentiment: NEGATIVE\n");
            break;
        case NEUTRAL:
            printf("Sentiment: NEUTRAL\n");
            break;
        case POSITIVE:
            printf("Sentiment: POSITIVE\n");
            break;
    }

    return 0;
}