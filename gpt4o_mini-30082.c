//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 50
#define MAX_SENTIMENT_WORDS 100

// A structure to hold sentiment words
typedef struct {
    char *positive[MAX_SENTIMENT_WORDS];
    char *negative[MAX_SENTIMENT_WORDS];
    int posCount;
    int negCount;
} SentimentWords;

// Function to initialize the sentiment words
void initSentimentWords(SentimentWords *sentiment) {
    sentiment->posCount = 0;
    sentiment->negCount = 0;

    // List of positive words
    sentiment->positive[sentiment->posCount++] = "happy";
    sentiment->positive[sentiment->posCount++] = "joy";
    sentiment->positive[sentiment->posCount++] = "love";
    sentiment->positive[sentiment->posCount++] = "excellent";
    sentiment->positive[sentiment->posCount++] = "good";
    
    // List of negative words
    sentiment->negative[sentiment->negCount++] = "sad";
    sentiment->negative[sentiment->negCount++] = "hate";
    sentiment->negative[sentiment->negCount++] = "poor";
    sentiment->negative[sentiment->negCount++] = "bad";
    sentiment->negative[sentiment->negCount++] = "terrible";
}

// Function to normalize a word (to lower case)
void normalizeWord(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to check if a word is positive
int isPositive(char *word, SentimentWords *sentiment) {
    for (int i = 0; i < sentiment->posCount; i++) {
        if (strcmp(word, sentiment->positive[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // Not positive
}

// Function to check if a word is negative
int isNegative(char *word, SentimentWords *sentiment) {
    for (int i = 0; i < sentiment->negCount; i++) {
        if (strcmp(word, sentiment->negative[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // Not negative
}

// Function to analyze sentiment from a file
void analyzeSentiment(char *filename) {
    SentimentWords sentiment;
    initSentimentWords(&sentiment);

    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int posCount = 0, negCount = 0;

    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " \n"); // Tokenize the line by spaces
        while (word != NULL) {
            normalizeWord(word);
            if (isPositive(word, &sentiment)) {
                posCount++;
            } else if (isNegative(word, &sentiment)) {
                negCount++;
            }
            word = strtok(NULL, " \n"); // Continue tokenizing
        }
    }

    fclose(file);

    printf("Total Positive Words: %d\n", posCount);
    printf("Total Negative Words: %d\n", negCount);

    if (posCount > negCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negCount > posCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    analyzeSentiment(argv[1]);
    return 0;
}