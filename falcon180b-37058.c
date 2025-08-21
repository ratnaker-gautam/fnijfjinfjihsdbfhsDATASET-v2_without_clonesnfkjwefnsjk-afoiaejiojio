//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(const char* filename, WordFrequency* frequencies) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(frequencies->word, word, len);
            frequencies->count++;
            frequencies++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void sort_frequencies(WordFrequency* frequencies, int num_words) {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (frequencies[j].count < frequencies[i].count) {
                WordFrequency temp = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp;
            }
        }
    }
}

void print_frequencies(WordFrequency* frequencies, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordFrequency frequencies[MAX_WORDS];
    int num_words = 0;

    read_file(argv[1], frequencies);
    num_words = sizeof(frequencies) / sizeof(frequencies[0]);

    sort_frequencies(frequencies, num_words);
    print_frequencies(frequencies, num_words);

    return 0;
}