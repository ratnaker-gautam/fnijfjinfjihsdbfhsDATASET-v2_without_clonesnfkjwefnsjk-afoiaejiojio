//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} Sentiment;

void initialize_sentiment(Sentiment* sentiment) {
    sentiment->num_words = 0;
}

void add_word(Sentiment* sentiment, char* word) {
    int i;
    for (i = 0; i < sentiment->num_words; i++) {
        if (strcmp(sentiment->words[i].word, word) == 0) {
            sentiment->words[i].count++;
            return;
        }
    }
    if (sentiment->num_words >= MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        exit(1);
    }
    strncpy(sentiment->words[sentiment->num_words].word, word, MAX_WORD_LENGTH);
    sentiment->words[sentiment->num_words].count = 1;
    sentiment->num_words++;
}

void print_sentiment(Sentiment* sentiment) {
    int i;
    printf("Sentiment:\n");
    for (i = 0; i < sentiment->num_words; i++) {
        printf("%s: %d\n", sentiment->words[i].word, sentiment->words[i].count);
    }
}

int main() {
    Sentiment sentiment;
    initialize_sentiment(&sentiment);
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        int len = strlen(word);
        if (len > 0 && isalpha(word[0])) {
            char* token = strtok(word, ",.?!;:");
            while (token!= NULL) {
                add_word(&sentiment, token);
                token = strtok(NULL, ",.?!;:");
            }
        }
    }
    print_sentiment(&sentiment);
    return 0;
}