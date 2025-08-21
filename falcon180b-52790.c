//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeFrequency(WordFrequency *frequency, int numWords) {
    for (int i = 0; i < numWords; i++) {
        frequency[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void sortWords(char **words, int numWords) {
    qsort(words, numWords, sizeof(char *), compareWords);
}

void printFrequency(WordFrequency *frequency, int numWords) {
    sortWords((char **)frequency, numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequency[i].word, frequency[i].count);
    }
}

int main() {
    srand(time(NULL));

    char *text = "The quick brown fox jumps over the lazy dog. The dog wakes up and chases the fox. The fox runs away and hides in a tree. The dog barks at the tree, but the fox won't come down. The dog gives up and goes back to sleep.";
    int textLength = strlen(text);

    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int numWords = 0;

    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        strcpy(words[numWords], word);
        numWords++;
        if (numWords >= MAX_WORDS) {
            break;
        }
        word = strtok(NULL, ",.?!;:");
    }

    WordFrequency frequency[numWords];
    initializeFrequency(frequency, numWords);

    for (int i = 0; i < textLength; i++) {
        if (isalpha(text[i])) {
            char c = tolower(text[i]);
            for (int j = 0; j < numWords; j++) {
                if (words[j][0] == c) {
                    frequency[j].count++;
                    break;
                }
            }
        }
    }

    printFrequency(frequency, numWords);

    return 0;
}