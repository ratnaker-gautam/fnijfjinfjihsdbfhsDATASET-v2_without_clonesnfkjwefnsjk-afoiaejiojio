//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readFile(FILE *file, WordCount *wordCounts) {
    char ch;
    int inWord = 0;
    char word[MAX_WORD_LEN];
    int wordLen = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            if (!inWord) {
                inWord = 1;
                word[wordLen++] = tolower(ch);
            } else {
                word[wordLen++] = tolower(ch);
            }
        } else {
            inWord = 0;
            word[wordLen] = '\0';
            if (wordLen > 0) {
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(wordCounts[i].word, word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
            }
            wordLen = 0;
        }
    }

    if (inWord) {
        word[wordLen] = '\0';
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
    }
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    readFile(file, wordCounts);

    fclose(file);

    printWordCounts(wordCounts);

    return 0;
}