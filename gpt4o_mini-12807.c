//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 1024
#define MAX_WORDS 100
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int sentiment;
} WordSentiment;

WordSentiment sentiments[] = {
    {"happy", 1},
    {"joy", 1},
    {"love", 1},
    {"great", 1},
    {"good", 1},
    {"sad", -1},
    {"hate", -1},
    {"bad", -1},
    {"angry", -1},
    {"terrible", -1}
};

int get_sentiment_score(const char *word) {
    for (int i = 0; i < sizeof(sentiments) / sizeof(sentiments[0]); i++) {
        if (strcasecmp(word, sentiments[i].word) == 0) {
            return sentiments[i].sentiment;
        }
    }
    return 0; // Neutral sentiment
}

void clean_input(char *input) {
    for (int i = 0; input[i]; i++) {
        input[i] = tolower(input[i]);
    }
}

void tokenize_input(char *input, char words[MAX_WORDS][MAX_WORD_LEN], int *word_count) {
    char *token = strtok(input, " ");
    *word_count = 0;

    while (token != NULL) {
        strncpy(words[*word_count], token, MAX_WORD_LEN);
        words[*word_count][MAX_WORD_LEN - 1] = '\0'; // Ensure null-termination
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

int analyze_sentiment(char *input) {
    clean_input(input);
    char words[MAX_WORDS][MAX_WORD_LEN];
    int word_count;
    
    tokenize_input(input, words, &word_count);

    int total_sentiment = 0;
    for (int i = 0; i < word_count; i++) {
        total_sentiment += get_sentiment_score(words[i]);
    }

    return total_sentiment;
}

void display_results(int score) {
    if (score > 0) {
        printf("Positive sentiment detected with a score of %d.\n", score);
    } else if (score < 0) {
        printf("Negative sentiment detected with a score of %d.\n", score);
    } else {
        printf("Neutral sentiment detected.\n");
    }
}

int main() {
    char input[MAX_INPUT];
    printf("Welcome to the C Sentiment Analysis Tool!\n");
    printf("Please enter a sentence to analyze its sentiment:\n");

    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        int sentiment_score = analyze_sentiment(input);
        display_results(sentiment_score);
    } else {
        printf("Failed to read input.\n");
    }

    return 0;
}