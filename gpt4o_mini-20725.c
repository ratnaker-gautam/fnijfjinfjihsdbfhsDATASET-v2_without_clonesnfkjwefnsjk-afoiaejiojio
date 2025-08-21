//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define POSITIVE_KEYWORDS_COUNT 5
#define NEGATIVE_KEYWORDS_COUNT 5

// Function Prototypes
void to_lowercase(char *str);
int analyze_sentiment(const char *text);
void print_sentiment_result(int result);

int main() {
    char text[MAX_TEXT_LENGTH];
    int sentiment_result;

    // Display a welcome message
    printf("Welcome to the Simple Sentiment Analysis Tool!\n");
    printf("Please enter a sentence to analyze the sentiment (or type 'exit' to quit):\n");

    while (1) {
        printf("Input: ");
        fgets(text, sizeof(text), stdin);
        // Remove the newline character at the end
        text[strcspn(text, "\n")] = 0;

        // Exit condition
        if (strcmp(text, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Analyze sentiment
        sentiment_result = analyze_sentiment(text);
        print_sentiment_result(sentiment_result);
    }

    return 0;
}

// Convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

// Analyze the sentiment of the text
int analyze_sentiment(const char *text) {
    const char *positive_keywords[POSITIVE_KEYWORDS_COUNT] = {
        "good", "happy", "great", "excellent", "love"
    };
    const char *negative_keywords[NEGATIVE_KEYWORDS_COUNT] = {
        "bad", "sad", "terrible", "hate", "awful"
    };

    char lower_text[MAX_TEXT_LENGTH];
    strcpy(lower_text, text);
    to_lowercase(lower_text);

    int positive_count = 0;
    int negative_count = 0;

    // Check for positive keywords
    for (int i = 0; i < POSITIVE_KEYWORDS_COUNT; i++) {
        if (strstr(lower_text, positive_keywords[i]) != NULL) {
            positive_count++;
        }
    }

    // Check for negative keywords
    for (int j = 0; j < NEGATIVE_KEYWORDS_COUNT; j++) {
        if (strstr(lower_text, negative_keywords[j]) != NULL) {
            negative_count++;
        }
    }

    // Determine sentiment
    if (positive_count > negative_count) {
        return 1; // Positive sentiment
    } else if (negative_count > positive_count) {
        return -1; // Negative sentiment
    } else {
        return 0; // Neutral sentiment
    }
}

// Print the result of sentiment analysis
void print_sentiment_result(int result) {
    if (result > 0) {
        printf("Sentiment Analysis Result: Positive Sentiment\n");
    } else if (result < 0) {
        printf("Sentiment Analysis Result: Negative Sentiment\n");
    } else {
        printf("Sentiment Analysis Result: Neutral Sentiment\n");
    }
}