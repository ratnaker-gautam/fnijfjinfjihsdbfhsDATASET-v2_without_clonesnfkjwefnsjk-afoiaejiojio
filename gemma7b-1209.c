//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_SIZE 20

int main() {
    char text[1000] = "I am a happy person. I love to eat candy. But I am also sad sometimes.";
    char words[MAX_WORD_SIZE][MAX_WORD_SIZE];
    int word_count = 0;

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token) {
        strcpy(words[word_count], token);
        word_count++;
        token = strtok(NULL, " ");
    }

    // Analyze each word sentiment
    for (int i = 0; i < word_count; i++) {
        int sentiment = analyze_word(words[i]);
        printf("%s has a sentiment of %d\n", words[i], sentiment);
    }

    return 0;
}

int analyze_word(char *word) {
    int sentiment = 0;
    // Check if the word is positive or negative
    if (is_positive(word)) {
        sentiment = 1;
    } else if (is_negative(word)) {
        sentiment = -1;
    } else {
        sentiment = 0;
    }
    return sentiment;
}

int is_positive(char *word) {
    char *positive_words[] = {"happy", "good", "joy", "love", "bright", "strong", "brave"};
    for (int i = 0; i < sizeof(positive_words) / sizeof(char *); i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative(char *word) {
    char *negative_words[] = {"sad", "bad", "awful", "hate", "fear", "weak", "hurt"};
    for (int i = 0; i < sizeof(negative_words) / sizeof(char *); i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}