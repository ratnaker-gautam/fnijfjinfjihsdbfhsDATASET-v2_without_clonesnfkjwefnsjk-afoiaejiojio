//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readFile(FILE* file, WordFrequency* frequencies) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            WordFrequency* current = frequencies;
            while (current->count >= MAX_WORDS) {
                current++;
            }
            if (strcmp(word, current->word) == 0) {
                current->count++;
            } else {
                strcpy(current->word, word);
                current->count = 1;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printFrequencies(WordFrequency* frequencies, int numWords) {
    WordFrequency* current = frequencies;
    while (current->count > 0 && numWords > 0) {
        printf("%s: %d\n", current->word, current->count);
        current++;
        numWords--;
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordFrequency frequencies[MAX_WORDS];
    readFile(file, frequencies);

    int numWords = 10;
    if (argc > 2) {
        numWords = atoi(argv[2]);
    }

    printFrequencies(frequencies, numWords);

    fclose(file);
    return 0;
}