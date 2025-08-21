//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 1024
#define POSITIVE_KEYWORDS 5
#define NEGATIVE_KEYWORDS 5

const char *positive_keywords[POSITIVE_KEYWORDS] = {
    "good", "happy", "great", "love", "excellent"
};

const char *negative_keywords[NEGATIVE_KEYWORDS] = {
    "bad", "sad", "terrible", "hate", "awful"
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int analyze_sentiment(const char *text) {
    int positive_count = 0;
    int negative_count = 0;

    char *token = strtok((char *)text, " ");
    while (token != NULL) {
        to_lowercase(token);

        for (int i = 0; i < POSITIVE_KEYWORDS; i++) {
            if (strcmp(token, positive_keywords[i]) == 0) {
                positive_count++;
            }
        }

        for (int i = 0; i < NEGATIVE_KEYWORDS; i++) {
            if (strcmp(token, negative_keywords[i]) == 0) {
                negative_count++;
            }
        }

        token = strtok(NULL, " ");
    }

    if (positive_count > negative_count) {
        return 1; // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

void display_sentiment_result(int result) {
    if (result == 1) {
        printf("The sentiment of the text is positive.\n");
    } else if (result == -1) {
        printf("The sentiment of the text is negative.\n");
    } else {
        printf("The sentiment of the text is neutral.\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter a text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, sizeof(text), stdin);

    // Remove newline character from fgets
    text[strcspn(text, "\n")] = 0;

    int sentiment_result = analyze_sentiment(text);
    display_sentiment_result(sentiment_result);

    return 0;
}