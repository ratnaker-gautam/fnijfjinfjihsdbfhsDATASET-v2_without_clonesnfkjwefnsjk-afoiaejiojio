//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void addWord(char* str, struct WordFrequency* wordFrequency, int count) {
    int i;
    for (i = 0; i < count; i++) {
        strcpy(wordFrequency[i].word, str);
        wordFrequency[i].frequency++;
    }
}

int compareWords(const void* a, const void* b) {
    struct WordFrequency* wordA = (struct WordFrequency*)a;
    struct WordFrequency* wordB = (struct WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWords(struct WordFrequency* wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(struct WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE* file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    int numWords = 0;
    struct WordFrequency wordFrequency[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[wordLength++] = tolower(ch);
        } else if (wordLength > 0) {
            addWord(word, wordFrequency, numWords);
            wordLength = 0;
        }
    }

    if (wordLength > 0) {
        addWord(word, wordFrequency, numWords);
    }

    fclose(file);

    printWords(wordFrequency, numWords);

    return 0;
}