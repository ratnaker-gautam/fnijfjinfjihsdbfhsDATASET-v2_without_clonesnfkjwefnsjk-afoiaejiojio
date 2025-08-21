//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_WORDS 100
#define MAX_POSITIVE_WORDS 50
#define MAX_NEGATIVE_WORDS 50

// Function to load words from a file into an array
int loadWords(const char *filename, char words[][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return -1;
    }
    
    int count = 0;
    while (fgets(words[count], MAX_LENGTH, file) && count < MAX_WORDS) {
        strtok(words[count], "\n"); // Remove trailing newline character
        count++;
    }
    fclose(file);
    return count;
}

// Function to analyze sentiment based on positive and negative words
int analyzeSentiment(const char *input, const char positiveWords[][MAX_LENGTH], int posCount,
                     const char negativeWords[][MAX_LENGTH], int negCount) {
    int score = 0;
    char *token = strtok((char *)input, " ");
    
    while (token != NULL) {
        for (int i = 0; i < posCount; i++) {
            if (strcmp(token, positiveWords[i]) == 0) {
                score++;
                break;
            }
        }
        for (int j = 0; j < negCount; j++) {
            if (strcmp(token, negativeWords[j]) == 0) {
                score--;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

// Function to print sentiment score
void printSentimentScore(int score) {
    if (score > 0) {
        printf("Overall Sentiment: Positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("Overall Sentiment: Negative (Score: %d)\n", score);
    } else {
        printf("Overall Sentiment: Neutral (Score: %d)\n", score);
    }
}

int main() {
    char positiveWords[MAX_POSITIVE_WORDS][MAX_LENGTH];
    char negativeWords[MAX_NEGATIVE_WORDS][MAX_LENGTH];
    
    int posCount = loadWords("positive-words.txt", positiveWords);
    int negCount = loadWords("negative-words.txt", negativeWords);
    
    if (posCount < 0 || negCount < 0) {
        return EXIT_FAILURE; // File load error
    }

    char input[MAX_LENGTH];
    printf("Enter a sentence for sentiment analysis (max %d chars): ", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);
    strtok(input, "\n"); // Remove trailing newline
    
    int sentimentScore = analyzeSentiment(input, positiveWords, posCount, negativeWords, negCount);
    printSentimentScore(sentimentScore);

    return EXIT_SUCCESS;
}