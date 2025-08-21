//Falcon-180B DATASET v1.0 Category: Recursive ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define SIZE 10
#define MAX_LENGTH 100

typedef struct {
    char *word;
    int length;
} Word;

void generateRandomString(char *str, int length);
int compareWords(const void *a, const void *b);
void printWords(Word *words, int numWords);
void sortWords(Word *words, int numWords);

int main() {
    srand(time(NULL));
    Word words[SIZE];
    int numWords = 0;

    while (numWords < SIZE) {
        char str[MAX_LENGTH];
        generateRandomString(str, rand() % MAX_LENGTH + 1);
        Word word = {str, strlen(str)};
        int found = 0;

        for (int i = 0; i < numWords; i++) {
            if (strcmp(word.word, words[i].word) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            words[numWords++] = word;
        }
    }

    printf("Unsorted words:\n");
    printWords(words, SIZE);

    sortWords(words, SIZE);

    printf("\nSorted words:\n");
    printWords(words, SIZE);

    return 0;
}

void generateRandomString(char *str, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[length] = '\0';
}

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printWords(Word *words, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

void sortWords(Word *words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);
}