//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE *file, char *filename) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            ungetc(ch, file);
            fscanf(file, "%s", filename + i);
            i += strlen(filename + i) + 1;
        }
    }
}

void count_words(char *filename, WordFrequency *word_frequencies) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            ungetc(ch, file);
            fscanf(file, "%s", word_frequencies[i].word);
            word_frequencies[i].frequency++;
            i++;
        }
    }
    fclose(file);
}

void sort_words(WordFrequency *word_frequencies) {
    int i, j;
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (word_frequencies[i].frequency < word_frequencies[j].frequency) {
                WordFrequency temp = word_frequencies[i];
                word_frequencies[i] = word_frequencies[j];
                word_frequencies[j] = temp;
            }
        }
    }
}

void print_words(WordFrequency *word_frequencies) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequencies[i].frequency > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    char filename[MAX_WORD_LENGTH];
    read_file(stdin, filename);
    WordFrequency word_frequencies[MAX_WORDS];
    count_words(filename, word_frequencies);
    sort_words(word_frequencies);
    print_words(word_frequencies);
    return 0;
}