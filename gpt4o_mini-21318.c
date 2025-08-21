//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTIMENT_WORDS 500
#define MAX_LINE_LENGTH 1024

// Function to read the sentiment words from a given file
int readSentimentWords(const char *filename, char sentimentWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open sentiment words file");
        return -1;
    }

    int count = 0;
    while (fgets(sentimentWords[count], MAX_WORD_LENGTH, file) && count < MAX_SENTIMENT_WORDS) {
        sentimentWords[count][strcspn(sentimentWords[count], "\n")] = 0; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to analyze the sentiment of a given line of text
int analyzeSentiment(const char *line,
                     char positiveWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH], int posCount,
                     char negativeWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH], int negCount) {
    int score = 0;

    char *token = strtok(line, " ");
    while (token != NULL) {
        for (int i = 0; i < posCount; i++) {
            if (strcasecmp(token, positiveWords[i]) == 0) {
                score++;
                break;
            }
        }
        
        for (int j = 0; j < negCount; j++) {
            if (strcasecmp(token, negativeWords[j]) == 0) {
                score--;
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    return score;
}

// Function to read text from a given file and perform sentiment analysis
void analyzeFile(const char *filename,
                 char positiveWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH], int posCount,
                 char negativeWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH], int negCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open input file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        int sentimentScore = analyzeSentiment(line, positiveWords, posCount, negativeWords, negCount);
        printf("Line: %sSentiment Score: %d\n", line, sentimentScore);
    }

    fclose(file);
}

// Main function for reading arguments and invoking the analysis
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <positive_words_file> <negative_words_file> <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char positiveWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH];
    char negativeWords[MAX_SENTIMENT_WORDS][MAX_WORD_LENGTH];

    // Read positive words
    int posCount = readSentimentWords(argv[1], positiveWords);
    if (posCount < 0) return EXIT_FAILURE;

    // Read negative words
    int negCount = readSentimentWords(argv[2], negativeWords);
    if (negCount < 0) return EXIT_FAILURE;

    // Analyze the input file
    analyzeFile(argv[3], positiveWords, posCount, negativeWords, negCount);

    return EXIT_SUCCESS;
}