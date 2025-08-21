//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE *fp, WordFrequency *word_frequency) {
    char line[MAX_WORD_LENGTH];
    char *word;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH - 1) {
                len = MAX_WORD_LENGTH - 1;
            }
            strncpy(word_frequency->word, word, len);
            word_frequency->word[len] = '\0';
            word_frequency->count++;
            word_frequency++;
            word = strtok(NULL, ",.!?;:");
        }
    }
}

void sort_word_frequency(WordFrequency *word_frequency, int size) {
    int i, j;
    WordFrequency temp;
    for (i = 0; i < size - 1; i++) {
        for (j = i + 1; j < size; j++) {
            if (word_frequency[j].count > word_frequency[i].count) {
                temp = word_frequency[i];
                word_frequency[i] = word_frequency[j];
                word_frequency[j] = temp;
            }
        }
    }
}

void print_word_frequency(WordFrequency *word_frequency, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordFrequency word_frequency[MAX_WORDS];
    int size = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(fp, word_frequency);
    fclose(fp);

    size = sizeof(word_frequency) / sizeof(word_frequency[0]);
    sort_word_frequency(word_frequency, size);
    print_word_frequency(word_frequency, size);

    return 0;
}