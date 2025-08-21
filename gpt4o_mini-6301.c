//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 1024
#define MAX_WORDS 100
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Function prototypes
void analyzeSentiment(const char *input);
int loadSentimentWords(const char *filename, char words[][20]);
int getSentimentScore(char *words[], int wordCount, char positive[][20], char negative[][20]);

// Main function
int main() {
    char input[MAX_INPUT];

    printf("Welcome to the Enthusiastic Sentiment Analyzer!\n");
    printf("Please enter a sentence: ");
    
    // Read user input
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline character

    analyzeSentiment(input);

    return 0;
}

// Function to analyze sentiment from user input
void analyzeSentiment(const char *input) {
    char *words[MAX_WORDS];
    int wordCount = 0;

    // Tokenizing input string into words
    char *token = strtok((char *)input, " ");
    while (token != NULL && wordCount < MAX_WORDS) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    // Load positive and negative words
    char positive[POSITIVE_WORDS][20];
    char negative[NEGATIVE_WORDS][20];

    loadSentimentWords("positive.txt", positive);
    loadSentimentWords("negative.txt", negative);

    // Get sentiment score
    int score = getSentimentScore(words, wordCount, positive, negative);
    
    // Display result
    if (score > 0) {
        printf("The sentiment of your input is Positive! 👍\n");
    } else if (score < 0) {
        printf("The sentiment of your input is Negative! 👎\n");
    } else {
        printf("The sentiment of your input is Neutral! 😐\n");
    }
}

// Function to load words from a file
int loadSentimentWords(const char *filename, char words[][20]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    int count = 0;
    while (fgets(words[count], sizeof(words[count]), file) != NULL && count < 10) {
        words[count][strcspn(words[count], "\n")] = 0; // Removing newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to calculate sentiment score
int getSentimentScore(char *words[], int wordCount, char positive[][20], char negative[][20]) {
    int score = 0;

    for (int i = 0; i < wordCount; i++) {
        for (int j = 0; j < POSITIVE_WORDS; j++) {
            if (strcasecmp(words[i], positive[j]) == 0) {
                score++;
                break;
            }
        }
        for (int j = 0; j < NEGATIVE_WORDS; j++) {
            if (strcasecmp(words[i], negative[j]) == 0) {
                score--;
                break;
            }
        }
    }
    
    return score;
}