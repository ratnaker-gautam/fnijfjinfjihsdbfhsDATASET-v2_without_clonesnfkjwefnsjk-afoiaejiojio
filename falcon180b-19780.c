//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    srand(time(NULL));
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    char* words[MAX_WORDS];
    int numWords = 0;
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Too many words in sentence.\n");
            return 1;
        }
        words[numWords++] = token;
        token = strtok(NULL, " ");
    }
    WordCount counts[MAX_WORDS];
    for (int i = 0; i < numWords; i++) {
        counts[i].word[0] = '\0';
        counts[i].count = 0;
    }
    for (int i = 0; i < numWords; i++) {
        int j;
        for (j = 0; j < i; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                break;
            }
        }
        if (j == i) {
            strcpy(counts[i].word, words[i]);
            counts[i].count++;
        }
    }
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        if (counts[i].word[0]!= '\0') {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
    return 0;
}