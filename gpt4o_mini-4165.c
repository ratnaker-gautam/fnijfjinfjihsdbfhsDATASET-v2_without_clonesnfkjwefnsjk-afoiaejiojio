//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50
#define MAX_INPUT_LENGTH 256

// Sentiment words
char *positive_words[] = {"good", "great", "happy", "fantastic", "love", "enjoy", "excellent", "wonderful", "amazing", "like"};
char *negative_words[] = {"bad", "terrible", "sad", "hate", "dislike", "awful", "horrible", "worst", "disappointing", "angry"};

// Function Declarations
void analyze_sentiment(char *input);
void tokenize_input(char *input, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count);
void categorize_sentiment(int positive_count, int negative_count);

int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Enter a sentence to analyze (or type 'exit' to quit):\n");

    while (1) {
        printf("Input: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        analyze_sentiment(input);
    }

    printf("Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}

// Function to analyze the sentiment of the input sentence
void analyze_sentiment(char *input) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;
    int positive_count = 0;
    int negative_count = 0;

    tokenize_input(input, words, &word_count);

    // Count positive and negative words
    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < sizeof(positive_words) / sizeof(positive_words[0]); j++) {
            if (strcasecmp(words[i], positive_words[j]) == 0) {
                positive_count++;
                break;
            }
        }

        for (int j = 0; j < sizeof(negative_words) / sizeof(negative_words[0]); j++) {
            if (strcasecmp(words[i], negative_words[j]) == 0) {
                negative_count++;
                break;
            }
        }
    }

    categorize_sentiment(positive_count, negative_count);
}

// Function to tokenize the input sentence into words
void tokenize_input(char *input, char words[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    char *token = strtok(input, " ");
    *word_count = 0;

    while (token != NULL && *word_count < MAX_WORDS) {
        strncpy(words[*word_count], token, MAX_WORD_LENGTH);
        words[*word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

// Function to categorize the sentiment based on word counts
void categorize_sentiment(int positive_count, int negative_count) {
    printf("Positive words count: %d\n", positive_count);
    printf("Negative words count: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Overall sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}