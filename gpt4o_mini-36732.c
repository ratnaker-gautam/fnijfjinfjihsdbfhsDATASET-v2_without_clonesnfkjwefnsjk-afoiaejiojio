//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char *positiveWords[POSITIVE_WORDS] = {"good", "happy", "great", "awesome", "fantastic", "love", "amazing", "excellent", "joy", "wonderful"};
const char *negativeWords[NEGATIVE_WORDS] = {"bad", "sad", "terrible", "horrible", "awful", "hate", "disappointing", "fail", "worst", "ugly"};

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isPositive(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positiveWords[i]) == 0) {
            return 1; // Positive word found
        }
    }
    return 0; // No positive word found
}

int isNegative(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negativeWords[i]) == 0) {
            return 1; // Negative word found
        }
    }
    return 0; // No negative word found
}

void analyzeSentiment(const char *text) {
    char word[100];
    int positiveCount = 0, negativeCount = 0;
    
    // Tokenize the input text based on whitespace
    char *token = strtok(text, " ");
    while (token != NULL) {
        toLowerCase(token);
        if (isPositive(token)) {
            positiveCount++;
        } else if (isNegative(token)) {
            negativeCount++;
        }
        token = strtok(NULL, " ");
    }

    // Determine overall sentiment
    if (positiveCount > negativeCount) {
        printf("Sentiment: Positive\n");
    } else if (negativeCount > positiveCount) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter a sentence for sentiment analysis (up to 1000 characters):\n");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        // Remove newline character from fgets
        text[strcspn(text, "\n")] = 0;
        analyzeSentiment(text);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}