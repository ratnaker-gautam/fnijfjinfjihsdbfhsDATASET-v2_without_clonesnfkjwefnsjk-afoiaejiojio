//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment values
#define POSITIVE 1
#define NEGATIVE -1
#define NEUTRAL 0

// Define the maximum length of a word
#define MAX_WORD_LENGTH 256

// Define the maximum number of words in a sentence
#define MAX_SENTENCE_LENGTH 1024

// Create a dictionary of words and their corresponding sentiment values
char *dictionary[] = {
    "love", POSITIVE,
    "hate", NEGATIVE,
    "happy", POSITIVE,
    "sad", NEGATIVE,
    "good", POSITIVE,
    "bad", NEGATIVE,
    "beautiful", POSITIVE,
    "ugly", NEGATIVE,
    "amazing", POSITIVE,
    "terrible", NEGATIVE,
};

// Get the sentiment value of a word
int get_sentiment(char *word) {
    // Iterate over the dictionary to find the word
    for (int i = 0; i < sizeof(dictionary) / sizeof(char *); i += 2) {
        if (strcmp(word, dictionary[i]) == 0) {
            // Return the sentiment value of the word
            return dictionary[i + 1];
        }
    }

    // If the word is not found in the dictionary, return NEUTRAL
    return NEUTRAL;
}

// Get the sentiment value of a sentence
int get_sentence_sentiment(char *sentence) {
    // Tokenize the sentence into words
    char *words[MAX_SENTENCE_LENGTH];
    int num_words = 0;
    char *token = strtok(sentence, " ");
    while (token != NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Get the sentiment value of each word
    int sentiment = 0;
    for (int i = 0; i < num_words; i++) {
        sentiment += get_sentiment(words[i]);
    }

    // Return the sentiment value of the sentence
    return sentiment;
}

// Print the sentiment of a sentence
void print_sentiment(char *sentence) {
    int sentiment = get_sentence_sentiment(sentence);

    if (sentiment > 0) {
        printf("The sentence '%s' has a positive sentiment.\n", sentence);
    } else if (sentiment < 0) {
        printf("The sentence '%s' has a negative sentiment.\n", sentence);
    } else {
        printf("The sentence '%s' has a neutral sentiment.\n", sentence);
    }
}

int main() {
    // Get the input sentence from the user
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Print the sentiment of the sentence
    print_sentiment(sentence);

    return 0;
}