//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void readWords(char *filename, WordFrequency *words, int maxWords) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    char line[1024];
    int numWords = 0;

    while (fgets(line, 1024, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v.,;:!?()[]{}<>");
        while (token!= NULL) {
            if (numWords >= maxWords) {
                break;
            }

            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            WordFrequency *existingWord = bsearch(word, words, numWords, sizeof(WordFrequency), compareWords);
            if (existingWord == NULL) {
                existingWord = &words[numWords];
                numWords++;
            }
            existingWord->count++;

            token = strtok(NULL, " \t\n\r\f\v.,;:!?()[]{}<>");
        }
    }

    fclose(file);
}

void printWords(WordFrequency *words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    readWords(argv[1], words, MAX_WORDS);
    printWords(words, numWords);

    return 0;
}