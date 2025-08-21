//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <errno.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int num_words;
} SentimentAnalysis;

void init_sentiment_analysis(SentimentAnalysis *analysis) {
    analysis->num_words = 0;
}

void add_word(SentimentAnalysis *analysis, const char *word) {
    if (analysis->num_words >= MAX_WORDS) {
        fprintf(stderr, "Error: Too many words\n");
        exit(1);
    }

    analysis->words[analysis->num_words].word = strdup(word);
    analysis->words[analysis->num_words].count = 1;
    analysis->num_words++;
}

void print_sentiment_analysis(SentimentAnalysis *analysis) {
    for (int i = 0; i < analysis->num_words; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].count);
    }
}

void destroy_sentiment_analysis(SentimentAnalysis *analysis) {
    for (int i = 0; i < analysis->num_words; i++) {
        free(analysis->words[i].word);
    }
    analysis->num_words = 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", argv[1]);
        exit(1);
    }

    SentimentAnalysis analysis;
    init_sentiment_analysis(&analysis);

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(&analysis, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_sentiment_analysis(&analysis);

    destroy_sentiment_analysis(&analysis);
    fclose(file);

    return 0;
}