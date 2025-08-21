//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void translateAlienLanguage(char *alienMessage) {
    int i = 0, j = 0;
    char englishMessage[MAX_WORD_LENGTH];

    while (alienMessage[i]) {
        if (isalpha(alienMessage[i])) {
            englishMessage[j++] = tolower(alienMessage[i]);
            while (isalpha(alienMessage[i]) && j < MAX_WORD_LENGTH - 1) {
                i++;
                englishMessage[j++] = tolower(alienMessage[i]);
            }
            englishMessage[j] = '\0';
            printf("%s ", englishMessage);
            j = 0;
        } else {
            i++;
        }
    }
}

int main() {
    char alienMessage[MAX_WORDS][MAX_WORD_LENGTH];
    int numWords = 0;

    printf("Enter alien message: ");
    fgets(alienMessage[numWords], MAX_WORD_LENGTH, stdin);
    numWords++;

    for (int i = 0; i < numWords; i++) {
        alienMessage[i][strcspn(alienMessage[i], "\n")] = '\0';
    }

    qsort(alienMessage, numWords, sizeof(char *), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s ", alienMessage[i]);
    }

    return 0;
}