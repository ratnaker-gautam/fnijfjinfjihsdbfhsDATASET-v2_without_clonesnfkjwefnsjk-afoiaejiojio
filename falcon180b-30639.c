//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount word_counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }
}

void add_word_to_counts(WordCount word_counts[], char word[]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    word_counts[i].word[0] = '\0';
    strcpy(word_counts[i].word, word);
    word_counts[i].count = 1;
}

void display_word_counts(WordCount word_counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORDS];

    initialize_word_counts(word_counts);

    file = fopen("input.txt", "r");

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                strcpy(word, token);
                add_word_to_counts(word_counts, word);
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    display_word_counts(word_counts);

    return 0;
}