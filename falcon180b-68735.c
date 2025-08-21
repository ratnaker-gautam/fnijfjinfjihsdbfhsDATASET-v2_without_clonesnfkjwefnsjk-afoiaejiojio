//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordFrequency words[MAX_NUM_WORDS];
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word is too long (max length is %d).\n", MAX_WORD_LENGTH);
                return 2;
            }
            strcpy(word, token);
            for (i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                if (wordCount >= MAX_NUM_WORDS) {
                    printf("Error: Too many unique words (max is %d).\n", MAX_NUM_WORDS);
                    return 3;
                }
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(words, wordCount, sizeof(WordFrequency), compareWords);

    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(inputFile);
    return 0;
}