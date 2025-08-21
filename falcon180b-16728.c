//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN 50
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void init_word_frequency(WordFrequency *word_frequency) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        word_frequency[i].word[0] = '\0';
        word_frequency[i].count = 0;
    }
}

bool is_valid_word(char *word) {
    int length = strlen(word);
    if (length <= 0 || length >= MAX_WORD_LEN) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

void add_word(WordFrequency *word_frequency, char *word) {
    int index = 0;
    while (index < MAX_NUM_WORDS && word_frequency[index].word[0]!= '\0') {
        index++;
    }
    if (index < MAX_NUM_WORDS) {
        strcpy(word_frequency[index].word, word);
        word_frequency[index].count = 0;
    }
}

void increment_word_count(WordFrequency *word_frequency, char *word) {
    int index = 0;
    while (index < MAX_NUM_WORDS && strcmp(word_frequency[index].word, word)!= 0) {
        index++;
    }
    if (index < MAX_NUM_WORDS) {
        word_frequency[index].count++;
    }
}

void print_word_frequency(WordFrequency *word_frequency) {
    printf("Word\t\tCount\n");
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        if (word_frequency[i].word[0]!= '\0') {
            printf("%s\t\t%d\n", word_frequency[i].word, word_frequency[i].count);
        }
    }
}

int main() {
    FILE *file;
    char word[MAX_WORD_LEN];
    char line[MAX_WORD_LEN];
    WordFrequency word_frequency[MAX_NUM_WORDS];
    init_word_frequency(word_frequency);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fscanf(file, "%s", line)!= EOF) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (is_valid_word(token)) {
                add_word(word_frequency, token);
                increment_word_count(word_frequency, token);
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    print_word_frequency(word_frequency);

    return 0;
}