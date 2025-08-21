//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

const char *positiveWords[POSITIVE_WORDS] = {"good", "happy", "great", "excellent", "love"};
const char *negativeWords[NEGATIVE_WORDS] = {"bad", "sad", "terrible", "hate", "awful"};

int isPositive(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;  // Positive sentiment
        }
    }
    return 0;  // Not positive
}

int isNegative(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1;  // Negative sentiment
        }
    }
    return 0;  // Not negative
}

void analyzeSentiment(const char *line) {
    char *token;
    int positiveCount = 0, negativeCount = 0;

    // Duplicate the line as strtok modifies the original string
    char *lineCopy = strdup(line);

    // Tokenize the input line
    token = strtok(lineCopy, " ");
    while (token != NULL) {
        if (isPositive(token)) {
            positiveCount++;
        } else if (isNegative(token)) {
            negativeCount++;
        }
        token = strtok(NULL, " ");
    }

    // Analyze the result
    printf("Positive words: %d\n", positiveCount);
    printf("Negative words: %d\n", negativeCount);
    if (positiveCount > negativeCount) {
        printf("Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }

    // Free the duplicated string
    free(lineCopy);
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Enter a line for sentiment analysis (type 'exit' to quit):\n");
    while (1) {
        fgets(line, MAX_LINE_LENGTH, stdin);
        line[strcspn(line, "\n")] = 0; // Remove newline character

        if (strcmp(line, "exit") == 0) {
            break; // Exit the program
        }

        analyzeSentiment(line);
    }

    return 0;
}