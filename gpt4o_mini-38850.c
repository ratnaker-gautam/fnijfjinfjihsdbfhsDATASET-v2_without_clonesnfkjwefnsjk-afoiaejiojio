//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char *positiveWords[POSITIVE_WORDS] = {
    "happy", "joy", "love", "excellent", "great", 
    "amazing", "wonderful", "fantastic", "positive", "good"
};

const char *negativeWords[NEGATIVE_WORDS] = {
    "sad", "hate", "terrible", "awful", "bad", 
    "disappointing", "horrible", "negative", "poor", "angry"
};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isPositiveWord(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isNegativeWord(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyzeSentiment(const char *input) {
    int positiveCount = 0;
    int negativeCount = 0;
    char word[MAX_WORD_LENGTH];
    const char *delimiter = " ,.!?;\n";

    char *copyInput = strdup(input);
    char *token = strtok(copyInput, delimiter);

    while (token) {
        toLowerCase(token);
        if (isPositiveWord(token)) {
            positiveCount++;
        } else if (isNegativeWord(token)) {
            negativeCount++;
        }
        token = strtok(NULL, delimiter);
    }

    free(copyInput);

    printf("\nSentiment Analysis Result:\n");
    if (positiveCount > negativeCount) {
        printf("Overall Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
    printf("Positive Words Count: %d\n", positiveCount);
    printf("Negative Words Count: %d\n", negativeCount);
}

int main() {
    char inputText[256];

    printf("Welcome to the Mind-Bending Sentiment Analysis Tool!\n");
    printf("Please enter your text for analysis (up to 255 characters):\n");
    
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        inputText[strcspn(inputText, "\n")] = 0; // Remove new line character
        analyzeSentiment(inputText);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}