//Falcon-180B DATASET v1.0 Category: Data mining ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readWords(char *filename, WordFrequency *wordFrequencies) {
    FILE *file = fopen(filename, "r");
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i;

    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        wordFrequencies[i].frequency = 0;
    }

    while (fscanf(file, "%s", word)!= EOF) {
        wordLength = strlen(word);
        if (wordLength >= MIN_WORD_LENGTH && wordLength <= MAX_WORD_LENGTH) {
            if (isalpha(word[0])) {
                word[wordLength - 1] = '\0'; // remove newline character
                tolower(word);
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(word, wordFrequencies[i].word) == 0) {
                        wordFrequencies[i].frequency++;
                        break;
                    }
                }
            }
        }
    }

    fclose(file);
}

void printWordFrequencies(WordFrequency *wordFrequencies) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordFrequency wordFrequencies[MAX_WORDS];
    readWords(argv[1], wordFrequencies);
    printWordFrequencies(wordFrequencies);

    return 0;
}