//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

// Function to print a message in a medieval style
void print_message(char* message) {
    printf("[");
    for (int i = 0; i < strlen(message); i++) {
        if (i % 2 == 0) {
            printf("%c", toupper(message[i]));
        } else {
            printf("%c", tolower(message[i]));
        }
    }
    printf("]\n");
}

// Function to analyze the sentiment of a sentence
void analyze_sentiment(char* sentence) {
    // Initialize variables
    int positive_words = 0;
    int negative_words = 0;

    // Split the sentence into words
    char* words[MAX_SENTENCE_LENGTH];
    int num_words = 0;
    char* token = strtok(sentence, " ");
    while (token != NULL) {
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, " ");
    }

    // Count the number of positive and negative words
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "good") == 0 || strcmp(words[i], "great") == 0) {
            positive_words++;
        } else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "bad") == 0 || strcmp(words[i], "awful") == 0) {
            negative_words++;
        }
    }

    // Print the sentiment of the sentence
    if (positive_words > negative_words) {
        print_message("The sentiment of the sentence is positive.");
    } else if (negative_words > positive_words) {
        print_message("The sentiment of the sentence is negative.");
    } else {
        print_message("The sentiment of the sentence is neutral.");
    }
}

int main() {
    // Get the user's input
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    analyze_sentiment(sentence);

    return 0;
}