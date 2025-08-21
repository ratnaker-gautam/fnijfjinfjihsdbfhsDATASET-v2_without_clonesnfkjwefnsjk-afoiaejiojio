//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Predefined lists of words
const char *positiveWords[POSITIVE_WORDS] = {
    "good", "happy", "excellent", "fortunate", "wonderful"
};

const char *negativeWords[NEGATIVE_WORDS] = {
    "bad", "sad", "terrible", "unfortunate", "horrible"
};

// Function to check if a word is in a given list
int isWordInList(const char *word, const char *list[], int listSize) {
    for (int i = 0; i < listSize; i++) {
        if (strcmp(word, list[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to analyze the sentiment of a sentence
void analyzeSentiment(const char *input) {
    char *token;
    int positiveCount = 0;
    int negativeCount = 0;

    // Create a copy of the input to avoid modifying the original string
    char *inputCopy = strdup(input);
    if (inputCopy == NULL) {
        perror("Failed to allocate memory");
        return;
    }

    // Tokenize the input string with space as the delimiter
    token = strtok(inputCopy, " ");
    while (token != NULL) {
        if (isWordInList(token, positiveWords, POSITIVE_WORDS)) {
            positiveCount++;
        } else if (isWordInList(token, negativeWords, NEGATIVE_WORDS)) {
            negativeCount++;
        }
        token = strtok(NULL, " ");
    }

    // Analyze results
    if (positiveCount > negativeCount) {
        printf("Overall sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }

    // Free the copied string memory
    free(inputCopy);
}

// Main function
int main() {
    char input[MAX_BUFFER];

    printf("Enter a sentence for sentiment analysis:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character from input
        input[strcspn(input, "\n")] = 0;
        analyzeSentiment(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }

    return 0;
}