//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define POS_WORD_COUNT 5
#define NEG_WORD_COUNT 5

const char *positive_words[POS_WORD_COUNT] = {
    "good",
    "happy",
    "joy",
    "love",
    "excellent"
};

const char *negative_words[NEG_WORD_COUNT] = {
    "bad",
    "sad",
    "hate",
    "terrible",
    "poor"
};

int is_positive(const char *word) {
    for (int i = 0; i < POS_WORD_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // Found positive word
        }
    }
    return 0; // Not a positive word
}

int is_negative(const char *word) {
    for (int i = 0; i < NEG_WORD_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // Found negative word
        }
    }
    return 0; // Not a negative word
}

void analyze_sentiment(const char *text, int *positive_count, int *negative_count) {
    char word[MAX_WORD_LENGTH] = {0};
    const char *p = text;
    
    while (*p) {
        // Skip white spaces
        while (*p && (*p == ' ' || *p == '\n' || *p == '\t')) p++;
        
        // Extract word
        int i = 0;
        while (*p && *p != ' ' && *p != '\n' && *p != '\t' && i < MAX_WORD_LENGTH - 1) {
            word[i++] = *p++;
        }
        word[i] = '\0'; // Null-terminate

        // Analyze the word
        if (is_positive(word)) {
            (*positive_count)++;
        } else if (is_negative(word)) {
            (*negative_count)++;
        }
    }
}

void print_analysis(int positive_count, int negative_count) {
    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("Overall sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall sentiment: Negative\n");
    } else {
        printf("Overall sentiment: Neutral\n");
    }
}

int main() {
    char text[MAX_LINE_LENGTH] = {0};
    int positive_count = 0;
    int negative_count = 0;

    printf("Enter text for sentiment analysis (end with CTRL+D):\n");

    // Read multiple lines of text
    while (fgets(text, sizeof(text), stdin)) {
        analyze_sentiment(text, &positive_count, &negative_count);
    }

    print_analysis(positive_count, negative_count);

    return 0;
}