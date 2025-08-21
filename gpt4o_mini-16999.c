//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1024
#define NUM_KEYWORDS 6
#define MAX_WORD_LENGTH 50

const char *positive_keywords[NUM_KEYWORDS] = {
    "good", "happy", "great", "fantastic", "love", "excellent"
};

const char *negative_keywords[NUM_KEYWORDS] = {
    "bad", "sad", "terrible", "horrible", "hate", "awful"
};

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int is_positive(const char *word) {
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strcmp(word, positive_keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative(const char *word) {
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strcmp(word, negative_keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyze_sentiment(const char *input) {
    char *token;
    char *input_copy = strdup(input);
    int positive_count = 0;
    int negative_count = 0;

    token = strtok(input_copy, " ,.!?\n");
    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, MAX_WORD_LENGTH);
        word[MAX_WORD_LENGTH - 1] = '\0'; // Null terminate to avoid overflow
        to_lower(word);
        
        if (is_positive(word)) {
            positive_count++;
        } else if (is_negative(word)) {
            negative_count++;
        }
        token = strtok(NULL, " ,.!?\n");
    }

    free(input_copy);

    printf("Positive words: %d\n", positive_count);
    printf("Negative words: %d\n", negative_count);

    if (positive_count > negative_count) {
        printf("Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Sentiment: Negative\n");
    } else {
        printf("Sentiment: Neutral\n");
    }
}

int main() {
    char input[MAX_INPUT];

    printf("Enter a text for sentiment analysis (max 1024 characters):\n");
    if (fgets(input, MAX_INPUT, stdin) != NULL) {
        analyze_sentiment(input);
    } else {
        fprintf(stderr, "Error reading input\n");
    }

    return 0;
}