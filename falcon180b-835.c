//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

void read_file(const char* filename, WordFrequency* word_frequencies) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH + 1];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < MAX_WORDS && word_frequencies[i].word[0]!= '\0'; i++) {
            if (strcmp(word, word_frequencies[i].word) == 0) {
                word_frequencies[i].frequency++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Warning: maximum number of words reached\n");
        }
    }

    fclose(file);
}

void sort_word_frequencies(WordFrequency* word_frequencies) {
    int i, j;
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS && word_frequencies[j].frequency > 0; j++) {
            if (word_frequencies[j].frequency > word_frequencies[i].frequency) {
                WordFrequency temp = word_frequencies[i];
                word_frequencies[i] = word_frequencies[j];
                word_frequencies[j] = temp;
            }
        }
    }
}

void print_word_frequencies(const WordFrequency* word_frequencies) {
    int i;
    for (i = 0; i < MAX_WORDS && word_frequencies[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].frequency);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordFrequency word_frequencies[MAX_WORDS];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    read_file(argv[1], word_frequencies);
    sort_word_frequencies(word_frequencies);
    print_word_frequencies(word_frequencies);

    return 0;
}