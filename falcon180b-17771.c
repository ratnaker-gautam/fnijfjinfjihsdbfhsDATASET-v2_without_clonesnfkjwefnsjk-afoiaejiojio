//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} WordCount;

void readWords(FILE *file, WordCount *wordCounts) {
    char word[WORD_SIZE];
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else {
            if (i > 0) {
                word[i] = '\0';
                for (int j = 0; j < i; j++) {
                    word[j] = tolower(word[j]);
                }
                if (strlen(word) > 0) {
                    int index = hash(word);
                    if (index >= 0 && index < MAX_WORDS) {
                        wordCounts[index].count++;
                    }
                }
                i = 0;
            }
        }
    }

    if (i > 0) {
        word[i] = '\0';
        for (int j = 0; j < i; j++) {
            word[j] = tolower(word[j]);
        }
        int index = hash(word);
        if (index >= 0 && index < MAX_WORDS) {
            wordCounts[index].count++;
        }
    }
}

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ *word++;
    }
    return hash % MAX_WORDS;
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *file;
    WordCount wordCounts[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    memset(wordCounts, 0, sizeof(wordCounts));
    readWords(file, wordCounts);

    fclose(file);

    printWordCounts(wordCounts);

    return 0;
}