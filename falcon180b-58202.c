//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *file, char *line, int max_size) {
    int len = 0;
    char c;

    while ((c = fgetc(file))!= EOF && len < max_size - 1) {
        if (isalpha(c)) {
            line[len++] = tolower(c);
        }
    }
    line[len] = '\0';
}

bool compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b) < 0;
}

void count_words(char *line, WordFrequency *word_freq) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (isalpha(word[i])) {
                break;
            }
        }
        if (i > 0) {
            word[i] = '\0';
            word_freq[i].count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_frequency(WordFrequency *word_freq) {
    qsort(word_freq, MAX_WORDS, sizeof(WordFrequency), compare_words);
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_freq[i].count > 0) {
            printf("%s\t%d\n", word_freq[i].word, word_freq[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    WordFrequency word_freq[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    int line_num = 0;
    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        line_num++;
        if (line_num % 1000 == 0) {
            printf("Processing line %d...\n", line_num);
        }
        read_file(file, line, MAX_WORD_LENGTH);
        count_words(line, word_freq);
    }

    fclose(file);
    print_word_frequency(word_freq);

    return 0;
}