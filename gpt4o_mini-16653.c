//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Function prototypes
int read_input(char *text);
void preprocess_text(char *text, char processed[MAX_WORDS][MAX_WORD_LENGTH], int *word_count);
int get_sentiment_score(char *word);
void analyze_sentiment(char processed[MAX_WORDS][MAX_WORD_LENGTH], int word_count, int *positive_score, int *negative_score);

int main() {
    char text[MAX_TEXT_LENGTH];
    char processed[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;
    int positive_score = 0;
    int negative_score = 0;

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a sentence for analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    
    if (read_input(text)) {
        preprocess_text(text, processed, &word_count);
        analyze_sentiment(processed, word_count, &positive_score, &negative_score);

        printf("Analysis Complete!\n");
        printf("Positive Score: %d\n", positive_score);
        printf("Negative Score: %d\n", negative_score);

        if (positive_score > negative_score) {
            printf("Overall Sentiment: Positive\n");
        } else if (negative_score > positive_score) {
            printf("Overall Sentiment: Negative\n");
        } else {
            printf("Overall Sentiment: Neutral\n");
        }
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}

// Function to read input from the user
int read_input(char *text) {
    if (fgets(text, MAX_TEXT_LENGTH, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(text);
        if (len > 0 && text[len - 1] == '\n') {
            text[len - 1] = '\0';
        }
        return 1; // Success
    }
    return 0; // Failure
}

// Function to preprocess text into words
void preprocess_text(char *text, char processed[MAX_WORDS][MAX_WORD_LENGTH], int *word_count) {
    char *token = strtok(text, " ");
    while (token != NULL && *word_count < MAX_WORDS) {
        strncpy(processed[*word_count], token, MAX_WORD_LENGTH);
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

// Function to get sentiment score of a word
int get_sentiment_score(char *word) {
    // A simple dictionary for sentiment scoring
    char *positive_words[] = {"happy", "joy", "love", "excellent", "great", "fantastic", NULL};
    char *negative_words[] = {"sad", "hate", "bad", "awful", "terrible", "horrible", NULL};

    for (int i = 0; positive_words[i] != NULL; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // Positive
        }
    }

    for (int i = 0; negative_words[i] != NULL; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return -1; // Negative
        }
    }

    return 0; // Neutral or unknown word
}

// Function to analyze sentiment based on preprocessed words
void analyze_sentiment(char processed[MAX_WORDS][MAX_WORD_LENGTH], int word_count, int *positive_score, int *negative_score) {
    for (int i = 0; i < word_count; i++) {
        int score = get_sentiment_score(processed[i]);
        if (score == 1) {
            (*positive_score)++;
        } else if (score == -1) {
            (*negative_score)++;
        }
    }
}