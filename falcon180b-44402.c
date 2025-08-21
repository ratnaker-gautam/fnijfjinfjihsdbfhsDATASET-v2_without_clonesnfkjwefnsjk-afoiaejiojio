//Falcon-180B DATASET v1.0 Category: Data mining ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(char *filename, WordFrequency *word_frequencies) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word_frequencies[i].word, word) == 0) {
                word_frequencies[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Error: Too many unique words in file\n");
            exit(1);
        }
    }

    fclose(file);
}

void print_frequencies(WordFrequency *word_frequencies) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_frequencies[i].count > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    read_file(argv[1], word_frequencies);
    print_frequencies(word_frequencies);

    return 0;
}