//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS 10
#define NEGATIVE_WORDS 10

const char *positive_words[POSITIVE_WORDS] = {
    "good", "happy", "excellent", "great", "joy", 
    "fortunate", "fantastic", "wonderful", "positive", "love"
};

const char *negative_words[NEGATIVE_WORDS] = {
    "bad", "sad", "terrible", "awful", "hate", 
    "unfortunate", "horrible", "negative", "angry", "disappointment"
};

int is_positive_word(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative_word(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyze_sentiment(const char *text) {
    char temp[MAX_TEXT_LENGTH];
    char *token;
    int positive_count = 0;
    int negative_count = 0;

    strcpy(temp, text);
    token = strtok(temp, " ,.!?");

    while (token != NULL) {
        if (is_positive_word(token)) {
            positive_count++;
        } else if (is_negative_word(token)) {
            negative_count++;
        }
        token = strtok(NULL, " ,.!?");
    }

    if (positive_count > negative_count) {
        printf("Sentiment: Positive (Score: %d positive, %d negative)\n", positive_count, negative_count);
    } else if (negative_count > positive_count) {
        printf("Sentiment: Negative (Score: %d positive, %d negative)\n", positive_count, negative_count);
    } else {
        printf("Sentiment: Neutral (Score: %d positive, %d negative)\n", positive_count, negative_count);
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    printf("Enter a text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    if (fgets(input_text, MAX_TEXT_LENGTH, stdin) != NULL) {
        input_text[strcspn(input_text, "\n")] = 0; // remove newline character
        analyze_sentiment(input_text);
    } else {
        printf("Error reading input text.\n");
    }

    return 0;
}