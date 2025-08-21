//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void read_file(FILE *file, WordFrequency *word_frequencies) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int found = 0;
        int j;
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word_frequencies[j].word, word) == 0) {
                word_frequencies[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (word_frequencies[MAX_WORDS - 1].frequency == 0) {
                strcpy(word_frequencies[MAX_WORDS - 1].word, word);
                word_frequencies[MAX_WORDS - 1].frequency = 1;
            } else {
                printf("Maximum number of words reached.\n");
            }
        }
    }
}

void sort_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    int i, j;
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (word_frequencies[j].frequency > word_frequencies[i].frequency) {
                WordFrequency temp = word_frequencies[i];
                word_frequencies[i] = word_frequencies[j];
                word_frequencies[j] = temp;
            }
        }
    }
}

void print_word_frequencies(WordFrequency *word_frequencies, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (word_frequencies[i].frequency > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(WordFrequency) * MAX_WORDS);
    read_file(file, word_frequencies);
    fclose(file);
    int num_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_frequencies[i].frequency > 0) {
            num_words++;
        }
    }
    sort_word_frequencies(word_frequencies, num_words);
    print_word_frequencies(word_frequencies, num_words);
    return 0;
}