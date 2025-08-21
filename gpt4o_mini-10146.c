//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_WORD_LENGTH 50

struct Sentiment {
    char positiveWords[10][MAX_WORD_LENGTH];
    char negativeWords[10][MAX_WORD_LENGTH];
    int posCount;
    int negCount;
};

// Initialize sentiment words
void initializeSentiment(struct Sentiment *sentiment) {
    // Positive words
    strcpy(sentiment->positiveWords[0], "good");
    strcpy(sentiment->positiveWords[1], "happy");
    strcpy(sentiment->positiveWords[2], "great");
    strcpy(sentiment->positiveWords[3], "excellent");
    strcpy(sentiment->positiveWords[4], "fantastic");
    sentiment->posCount = 5;

    // Negative words
    strcpy(sentiment->negativeWords[0], "bad");
    strcpy(sentiment->negativeWords[1], "sad");
    strcpy(sentiment->negativeWords[2], "terrible");
    strcpy(sentiment->negativeWords[3], "awful");
    strcpy(sentiment->negativeWords[4], "horrible");
    sentiment->negCount = 5;
}

// Function to analyze sentiment of a string
int analyzeSentiment(const char *line, struct Sentiment *sentiment) {
    int score = 0;
    char word[MAX_WORD_LENGTH];
    char *token;

    // Tokenize the line into words
    char *lineCopy = strdup(line);
    token = strtok(lineCopy, " ");

    while (token != NULL) {
        // Check for positive words
        for (int i = 0; i < sentiment->posCount; i++) {
            if (strcmp(token, sentiment->positiveWords[i]) == 0) {
                score++;
                break;
            }
        }

        // Check for negative words
        for (int i = 0; i < sentiment->negCount; i++) {
            if (strcmp(token, sentiment->negativeWords[i]) == 0) {
                score--;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    
    free(lineCopy);
    return score;
}

// Main function to read lines and perform sentiment analysis
int main() {
    struct Sentiment sentiment;
    char *lines[MAX_LINES];
    char buffer[256];
    int totalScore = 0;
    int lineCount = 0;

    initializeSentiment(&sentiment);

    printf("Enter lines of text (type 'exit' to stop):\n");

    while (lineCount < MAX_LINES) {
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        // Allocate memory for line and copy buffer
        lines[lineCount] = malloc(strlen(buffer) + 1);
        strcpy(lines[lineCount], buffer);

        // Analyze sentiment for the line
        int score = analyzeSentiment(lines[lineCount], &sentiment);
        totalScore += score;
        lineCount++;

        // Print the sentiment score for the line
        printf("Sentiment score for line: %d\n", score);
    }

    // Print overall sentiment score
    printf("\nOverall sentiment score: %d\n", totalScore);

    // Free allocated memory
    for (int i = 0; i < lineCount; i++) {
        free(lines[i]);
    }

    return 0;
}