//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency *word_frequency, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_frequency[i].count = 0;
        strcpy(word_frequency[i].word, "");
    }
}

void update_word_frequency(WordFrequency *word_frequency, char *word) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (tolower(word[i]) == '\0') {
            strncpy(word_frequency[0].word, word, i);
            word_frequency[0].count++;
            break;
        }
    }
}

void print_word_frequency(WordFrequency *word_frequency, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (word_frequency[i].count > 0) {
            printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_SENTENCES];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    WordFrequency word_frequency[MAX_WORDS];

    initialize_word_frequency(word_frequency, MAX_WORDS);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_SENTENCES, file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            update_word_frequency(word_frequency, word);
            token = strtok(NULL, " ");
            num_words++;
        }
    }

    fclose(file);

    print_word_frequency(word_frequency, num_words);

    return 0;
}