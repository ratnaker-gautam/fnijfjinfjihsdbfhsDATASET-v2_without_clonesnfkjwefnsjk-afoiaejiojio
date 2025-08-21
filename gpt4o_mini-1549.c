//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positiveWords[POSITIVE_WORDS_COUNT] = {"happy", "joy", "love", "great", "fantastic"};
const char *negativeWords[NEGATIVE_WORDS_COUNT] = {"sad", "hate", "bad", "terrible", "awful"};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int isPositiveWord(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;  // Word is positive
        }
    }
    return 0;  // Word is not positive
}

int isNegativeWord(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1;  // Word is negative
        }
    }
    return 0;  // Word is not negative
}

void analyzeSentiment(const char *text, int *positiveCount, int *negativeCount) {
    char *token;
    char *textCopy = malloc(strlen(text) + 1);
    if (textCopy == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    strcpy(textCopy, text);
    token = strtok(textCopy, " ");
    
    while (token != NULL) {
        toLowerCase(token);
        if (isPositiveWord(token)) {
            (*positiveCount)++;
        } else if (isNegativeWord(token)) {
            (*negativeCount)++;
        }
        token = strtok(NULL, " ");
    }
    
    free(textCopy);
}

int main() {
    char inputText[MAX_TEXT_LENGTH];
    int positiveCount = 0;
    int negativeCount = 0;

    printf("Enter text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    if (fgets(inputText, sizeof(inputText), stdin) == NULL) {
        perror("Error reading input");
        return EXIT_FAILURE;
    }
    
    // Remove newline character if present
    size_t len = strlen(inputText);
    if (len > 0 && inputText[len - 1] == '\n') {
        inputText[len - 1] = '\0';
    }

    analyzeSentiment(inputText, &positiveCount, &negativeCount);

    printf("\nSentiment Analysis Results:\n");
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);

    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }

    return EXIT_SUCCESS;
}