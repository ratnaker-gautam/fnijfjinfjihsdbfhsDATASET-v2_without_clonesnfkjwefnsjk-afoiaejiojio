//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char *filename;
    int num_words;
    WordFrequency words[MAX_WORDS];
} TextAnalysis;

bool is_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void add_word(TextAnalysis *analysis, char *word) {
    int i;
    for (i = 0; i < analysis->num_words; i++) {
        if (strcmp(analysis->words[i].word, word) == 0) {
            analysis->words[i].frequency++;
            return;
        }
    }
    if (analysis->num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(analysis->words[analysis->num_words].word, word);
    analysis->words[analysis->num_words].frequency = 1;
    analysis->num_words++;
}

void print_analysis(TextAnalysis *analysis) {
    int i;
    for (i = 0; i < analysis->num_words; i++) {
        printf("%s: %d\n", analysis->words[i].word, analysis->words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    TextAnalysis analysis;
    analysis.filename = argv[1];
    FILE *file = fopen(analysis.filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char word[MAX_WORD_LENGTH];
    char *token;
    analysis.num_words = 0;
    while ((token = strtok(NULL, ",.?!;:\"'"))!= NULL) {
        if (is_word(token)) {
            add_word(&analysis, token);
        }
    }
    fclose(file);
    print_analysis(&analysis);
    return 0;
}