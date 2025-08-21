//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* w1 = a;
    const WordCount* w2 = b;
    return strcmp(w1->word, w2->word);
}

void loadWords(FILE* file, WordCount words[]) {
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(words[hash(word) % MAX_WORDS].word, word, len);
            words[hash(word) % MAX_WORDS].count++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }
}

int hash(const char* str) {
    int hash = 0;
    while (*str) {
        hash = (hash * 31) ^ tolower(*str++);
    }
    return hash;
}

void printWords(WordCount words[]) {
    qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }
    WordCount words[MAX_WORDS];
    loadWords(file, words);
    fclose(file);
    printWords(words);
    return 0;
}