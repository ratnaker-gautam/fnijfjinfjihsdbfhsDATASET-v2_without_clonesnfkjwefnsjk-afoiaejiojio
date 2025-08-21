//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

char *positive_words[POSITIVE_WORDS_COUNT] = {"good", "happy", "excellent", "great", "wonderful"};
char *negative_words[NEGATIVE_WORDS_COUNT] = {"bad", "sad", "terrible", "horrible", "awful"};

int is_positive(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1; // Positive sentiment
        }
    }
    return 0; // Not positive
}

int is_negative(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1; // Negative sentiment
        }
    }
    return 0; // Not negative
}

void analyze_sentiment(char *sentence, int *positive_count, int *negative_count, int index) {
    // Tokenize the sentence using space as a delimiter
    char *word = strtok(index == 0 ? sentence : NULL, " ");
    
    // Base case: if token is NULL, return
    if (word == NULL) {
        return;
    }
    
    // Analyze the current word
    if (is_positive(word)) {
        (*positive_count)++;
    } else if (is_negative(word)) {
        (*negative_count)++;
    }

    // Recursive call for the next word
    analyze_sentiment(sentence, positive_count, negative_count, 1);
}

void display_results(int positive_count, int negative_count) {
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
    char sentence[MAX_WORD_LENGTH * MAX_WORDS];
    int positive_count = 0;
    int negative_count = 0;
    
    printf("Enter a sentence to analyze its sentiment:\n");
    fgets(sentence, sizeof(sentence), stdin);
    
    // Remove the newline character from the input
    sentence[strcspn(sentence, "\n")] = 0;
    
    analyze_sentiment(sentence, &positive_count, &negative_count, 0);
    display_results(positive_count, negative_count);
    
    return 0;
}