//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = (const WordCount *) a;
    const WordCount *wordB = (const WordCount *) b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char sentence[], WordCount words[]) {
    char *token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        int length = strlen(token);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            for (int i = 0; i < MAX_WORD_LENGTH; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void printWords(WordCount words[]) {
    qsort(words, MAX_WORD_LENGTH, sizeof(WordCount), compareWords);

    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char input[MAX_SENTENCES];
    WordCount words[MAX_WORD_LENGTH];

    initializeWords(words);

    printf("Enter sentences:\n");
    fgets(input, MAX_SENTENCES, stdin);

    countWords(input, words);
    printWords(words);

    return 0;
}