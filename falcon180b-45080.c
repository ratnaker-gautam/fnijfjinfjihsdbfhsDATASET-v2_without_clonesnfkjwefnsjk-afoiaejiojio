//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*) a;
    const WordFrequency* wordB = (const WordFrequency*) b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char* text, WordFrequency* words, int numWords) {
    char* word = strtok(text, ",.!?;:\"'()[]{}<>");
    while (word!= NULL && numWords > 0) {
        int len = strlen(word);
        if (len > 0 && len <= MAX_WORD_LEN) {
            for (int i = 0; i < len; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    len = i;
                    break;
                }
            }
            word[len] = '\0';

            WordFrequency* w = bsearch(word, words, numWords, sizeof(WordFrequency), compareWords);
            if (w == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                w = &words[numWords++];
                strcpy(w->word, word);
                w->count = 1;
            } else {
                w->count++;
            }
        }
        word = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }
}

void printWords(WordFrequency* words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%-15s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[1000000];
    printf("Enter text to analyze: ");
    fgets(text, sizeof(text), stdin);

    int numWords = 0;
    WordFrequency* words = malloc(sizeof(WordFrequency) * MAX_WORDS);

    countWords(text, words, numWords);
    printWords(words, numWords);

    free(words);
    return 0;
}