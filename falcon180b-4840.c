//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readWords(char* filename, WordCount* wordCounts) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LEN];
    int wordLen = 0;
    while (fscanf(file, "%s", word)!= EOF) {
        wordLen = strlen(word);
        if (wordLen > MAX_WORD_LEN) {
            printf("Word too long: %s\n", word);
            exit(1);
        }

        for (int i = 0; i < wordLen; i++) {
            if (!isalpha(word[i])) {
                printf("Invalid character in word: %s\n", word);
                exit(1);
            }
        }

        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
    }

    fclose(file);
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        exit(1);
    }

    char inputFileName[MAX_WORD_LEN];
    strcpy(inputFileName, argv[1]);

    char outputFileName[MAX_WORD_LEN];
    strcpy(outputFileName, argv[2]);

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    readWords(inputFileName, wordCounts);
    printWordCounts(wordCounts);

    return 0;
}