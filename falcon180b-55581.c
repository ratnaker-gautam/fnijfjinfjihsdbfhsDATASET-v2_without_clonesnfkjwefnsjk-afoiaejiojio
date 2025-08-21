//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeWords(WordFrequency* words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void readFile(FILE* file, WordFrequency* words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            word[strcspn(word, "0123456789")] = '\0';
            int index = bsearch(word, words, MAX_WORDS, sizeof(WordFrequency), compareWords);
            if (index == MAX_WORDS) {
                if (words[MAX_WORDS - 1].count == 0) {
                    strcpy(words[MAX_WORDS - 1].word, word);
                    words[MAX_WORDS - 1].count = 1;
                } else {
                    printf("Error: maximum number of words reached.\n");
                }
            } else {
                words[index].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printWords(WordFrequency* words) {
    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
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
        printf("Error: could not open file.\n");
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    initializeWords(words);
    readFile(file, words);
    fclose(file);

    printWords(words);

    return 0;
}