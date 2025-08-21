//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(FILE* file, char* buffer, int max_size) {
    int ch = fgetc(file);
    int i = 0;

    while (ch!= EOF && i < max_size - 1) {
        buffer[i++] = ch;
        ch = fgetc(file);
    }

    buffer[i] = '\0';
}

void tokenize(char* buffer, WordFrequency* frequencies) {
    char* word = strtok(buffer, ",.!?;:\"'");

    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH && word[i]!= '\0'; i++) {
            frequencies[i].word[i] = word[i];
        }
        frequencies[i].word[i] = '\0';
        frequencies[i].count++;
        word = strtok(NULL, ",.!?;:\"'");
    }
}

void print_frequencies(WordFrequency* frequencies, int num_words) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        if (frequencies[i].count > 0) {
            printf("%s\t%d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char buffer[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];

    int num_words = 0;

    while (fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        read_file(file, buffer, MAX_WORD_LENGTH);
        tokenize(buffer, frequencies);
        num_words++;
    }

    fclose(file);

    print_frequencies(frequencies, num_words);

    return 0;
}