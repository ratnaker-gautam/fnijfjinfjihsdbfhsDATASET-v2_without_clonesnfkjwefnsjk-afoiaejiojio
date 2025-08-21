//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initWords(WordFrequency words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    WordFrequency wordA = *(WordFrequency *)a;
    WordFrequency wordB = *(WordFrequency *)b;

    return strcmp(wordA.word, wordB.word);
}

void addWord(WordFrequency words[], char word[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "") == 0) {
            strcpy(words[i].word, word);
            words[i].count = 1;
            return;
        }
    }
}

void printWords(WordFrequency words[]) {
    qsort(words, MAX_WORDS, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];

    initWords(words);

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            addWord(words, word);

            token = strtok(NULL, ",.?!;:");
        }
    }

    printWords(words);

    return 0;
}