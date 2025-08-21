//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFreq;

void initWords(WordFreq words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
        strcpy(words[i].word, "");
    }
}

int compareWords(const void *a, const void *b) {
    WordFreq *wordA = (WordFreq *) a;
    WordFreq *wordB = (WordFreq *) b;

    if (wordA->count < wordB->count) {
        return 1;
    } else if (wordA->count > wordB->count) {
        return -1;
    } else {
        return 0;
    }
}

void printWords(WordFreq words[], int numWords) {
    qsort(words, numWords, sizeof(WordFreq), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    WordFreq words[MAX_WORDS];

    initWords(words);

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int wordLen = strlen(token);

            if (wordLen > 0 && wordLen <= MAX_WORD_LEN) {
                strcpy(words[hash(token) % MAX_WORDS].word, token);
                words[hash(token) % MAX_WORDS].count++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWords(words, MAX_WORDS);

    return 0;
}

int hash(char *str) {
    int hash = 0;

    for (int i = 0; i < strlen(str); i++) {
        hash += str[i];
    }

    return hash % MAX_WORDS;
}