//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_TEXT_LENGTH 1000
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positive_words[POSITIVE_WORDS_COUNT] = {
    "happy", "good", "excellent", "great", "joy"
};

const char *negative_words[NEGATIVE_WORDS_COUNT] = {
    "sad", "bad", "terrible", "horrible", "angry"
};

int is_positive_word(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative_word(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int analyze_sentiment(const char *text) {
    char word[MAX_WORD_LENGTH];
    int score = 0;

    const char *delimiter = " ";
    char *token = strtok(text, delimiter);
    
    while (token != NULL) {
        if (is_positive_word(token)) {
            score++;
        } else if (is_negative_word(token)) {
            score--;
        }
        token = strtok(NULL, delimiter);
    }

    return score;
}

void print_sentiment_result(int score) {
    if (score > 0) {
        printf("Overall sentiment: Positive (Score: %d)\n", score);
    } else if (score < 0) {
        printf("Overall sentiment: Negative (Score: %d)\n", score);
    } else {
        printf("Overall sentiment: Neutral (Score: %d)\n", score);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("Please enter a text for analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    
    if (fgets(text, sizeof(text), stdin) != NULL) {
        // Remove newline character from input
        text[strcspn(text, "\n")] = 0;
        
        int score = analyze_sentiment(text);
        print_sentiment_result(score);
    } else {
        printf("Error reading input.\n");
        return 1;
    }

    return 0;
}