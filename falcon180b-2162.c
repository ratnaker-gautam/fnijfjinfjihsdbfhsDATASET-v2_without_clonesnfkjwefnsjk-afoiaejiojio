//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

typedef struct {
    word_t words[MAX_WORDS];
    int num_words;
} sentiment_t;

sentiment_t sentiment;

void init_sentiment() {
    sentiment.num_words = 0;
}

void add_word(char *word) {
    word_t *w;
    for (int i = 0; i < sentiment.num_words; i++) {
        if (strcmp(sentiment.words[i].word, word) == 0) {
            sentiment.words[i].count++;
            return;
        }
    }
    w = &sentiment.words[sentiment.num_words];
    strcpy(w->word, word);
    w->count = 1;
    sentiment.num_words++;
}

void analyze_sentiment() {
    double positive = 0, negative = 0, neutral = 0;
    for (int i = 0; i < sentiment.num_words; i++) {
        if (strcmp(sentiment.words[i].word, "happy") == 0 || strcmp(sentiment.words[i].word, "joy") == 0) {
            positive += sentiment.words[i].count;
        } else if (strcmp(sentiment.words[i].word, "sad") == 0 || strcmp(sentiment.words[i].word, "anger") == 0) {
            negative += sentiment.words[i].count;
        } else {
            neutral += sentiment.words[i].count;
        }
    }
    printf("Positive: %.2f%%\n", positive / (double)sentiment.num_words * 100);
    printf("Negative: %.2f%%\n", negative / (double)sentiment.num_words * 100);
    printf("Neutral: %.2f%%\n", neutral / (double)sentiment.num_words * 100);
}

int is_word(char *str) {
    char *p = strtok(str, ",.?!;:");
    while (p!= NULL) {
        if (strlen(p) > 0 && isalpha(p[0])) {
            return 1;
        }
        p = strtok(NULL, ",.?!;:");
    }
    return 0;
}

int main() {
    FILE *fp;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    char *p;
    int count = 0;
    init_sentiment();
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            if (is_word(p)) {
                strcpy(word, p);
                add_word(word);
            }
            p = strtok(NULL, ",.?!;:");
        }
        count++;
        if (count % 1000 == 0) {
            printf("Processed %d lines.\n", count);
        }
    }
    fclose(fp);
    analyze_sentiment();
    return 0;
}