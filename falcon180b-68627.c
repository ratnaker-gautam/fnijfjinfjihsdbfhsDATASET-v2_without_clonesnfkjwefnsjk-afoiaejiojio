//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[1000];
    char *token;
    WordFrequency words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    printf("Enter some text:\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, ",.!?;:\"'()[]{}<>");
    while (token!= NULL) {
        if (numWords >= MAX_NUM_WORDS) {
            printf("Sorry, too many words!\n");
            return 1;
        }
        for (i = 0; i < strlen(token); i++) {
            if (!isalpha(token[i])) {
                token[i] = '\0';
            }
        }
        strcpy(words[numWords].word, token);
        words[numWords].frequency = 1;
        numWords++;
        token = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}