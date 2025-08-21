//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readWords(FILE* inputFile, WordFrequency words[]) {
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    while (fscanf(inputFile, "%s", word)!= EOF) {
        for (int i = 0; i < strlen(word); i++) {
            if (isalpha(word[i])) {
                word[wordLength++] = tolower(word[i]);
            }
        }
        word[wordLength] = '\0';
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].frequency++;
                break;
            }
        }
        if (strcmp(word, "")!= 0) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, "") == 0) {
                    strcpy(words[i].word, word);
                    words[i].frequency = 1;
                    break;
                }
            }
        }
    }
}

void writeWordFrequencies(FILE* outputFile, WordFrequency words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            fprintf(outputFile, "%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE* inputFile = fopen(argv[1], "r");
    FILE* outputFile = fopen(argv[2], "w");
    if (inputFile == NULL || outputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    WordFrequency words[MAX_WORDS];
    memset(words, 0, sizeof(WordFrequency) * MAX_WORDS);
    readWords(inputFile, words);
    writeWordFrequencies(outputFile, words);
    fclose(inputFile);
    fclose(outputFile);
    return 0;
}