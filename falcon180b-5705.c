//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readWords(char* filename, WordFrequency words[]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        int index = 0;
        while (index < MAX_WORDS && strcmp(words[index].word, word)!= 0) {
            index++;
        }

        if (index == MAX_WORDS) {
            printf("Warning: maximum number of words reached\n");
        } else {
            words[index].count++;
        }
    }

    fclose(file);
}

void writeWords(char* filename, WordFrequency words[]) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        exit(1);
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            fprintf(file, "%s %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);
}

int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    memset(words, 0, sizeof(WordFrequency) * MAX_WORDS);

    readWords(argv[1], words);
    writeWords(argv[2], words);

    return 0;
}