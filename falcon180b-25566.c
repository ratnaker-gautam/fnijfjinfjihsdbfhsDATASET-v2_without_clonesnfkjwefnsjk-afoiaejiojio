//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 80
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize(WordFrequency *word_frequency) {
    memset(word_frequency, 0, sizeof(WordFrequency) * MAX_NUM_WORDS);
}

void add_word(WordFrequency *word_frequency, char *word) {
    int i = 0;
    while (i < MAX_NUM_WORDS && strcmp(word_frequency[i].word, word)!= 0) {
        i++;
    }
    if (i == MAX_NUM_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    word_frequency[i].count++;
}

void print_word_frequency(WordFrequency *word_frequency) {
    int i = 0;
    while (i < MAX_NUM_WORDS && strcmp(word_frequency[i].word, "")!= 0) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
        i++;
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_NUM_WORDS];

    initialize(word_frequency);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                strncat(word, &line[i], 1);
            } else {
                add_word(word_frequency, word);
                strcpy(word, "");
            }
            i++;
        }
        if (strlen(word) > 0) {
            add_word(word_frequency, word);
        }
    }

    fclose(file);

    print_word_frequency(word_frequency);

    return 0;
}