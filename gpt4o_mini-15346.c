//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_POSITIVE_WORDS 10
#define MAX_NEGATIVE_WORDS 10

const char *positive_words[MAX_POSITIVE_WORDS] = {
    "happy", "good", "great", "excellent", "joy", 
    "love", "wonderful", "amazing", "fantastic", "positive"
};

const char *negative_words[MAX_NEGATIVE_WORDS] = {
    "sad", "bad", "terrible", "awful", "hate", 
    "horrible", "poor", "disappointing", "negative", "angry"
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_positive_word(const char *word) {
    for (int i = 0; i < MAX_POSITIVE_WORDS; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative_word(const char *word) {
    for (int i = 0; i < MAX_NEGATIVE_WORDS; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void analyze_sentiment(const char *text, int *positive_count, int *negative_count) {
    char word[MAX_WORD_LENGTH];
    int word_index = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if (isalnum(text[i])) {
            word[word_index++] = text[i];
        } else if (word_index > 0) {
            word[word_index] = '\0';
            to_lowercase(word);
            if (is_positive_word(word)) {
                (*positive_count)++;
            } else if (is_negative_word(word)) {
                (*negative_count)++;
            }
            word_index = 0;
        }
    }

    // Handle the last word if there's no trailing space
    if (word_index > 0) {
        word[word_index] = '\0';
        to_lowercase(word);
        if (is_positive_word(word)) {
            (*positive_count)++;
        } else if (is_negative_word(word)) {
            (*negative_count)++;
        }
    }
}

void display_sentiment(int positive_count, int negative_count) {
    if (positive_count > negative_count) {
        printf("The sentiment is positive with %d positive words and %d negative words.\n", positive_count, negative_count);
    } else if (negative_count > positive_count) {
        printf("The sentiment is negative with %d negative words and %d positive words.\n", negative_count, positive_count);
    } else {
        printf("The sentiment is neutral with %d positive words and %d negative words.\n", positive_count, negative_count);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    int positive_count = 0;
    int negative_count = 0;

    printf("Enter the text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH - 1);
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove newline character from fgets input
    text[strcspn(text, "\n")] = 0;

    analyze_sentiment(text, &positive_count, &negative_count);
    display_sentiment(positive_count, negative_count);

    return 0;
}