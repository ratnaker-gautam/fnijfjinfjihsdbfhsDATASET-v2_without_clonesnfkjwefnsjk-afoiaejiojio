//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readSentence(char* sentence, int* index, char words[MAX_SENTENCES][MAX_WORD_LENGTH]) {
    char* token = strtok(sentence, ",.?!;:");
    int wordIndex = 0;

    while (token!= NULL) {
        strcpy(words[*index], token);
        (*index)++;

        if (*index >= MAX_SENTENCES) {
            printf("Error: Sentence contains too many words.\n");
            exit(1);
        }

        token = strtok(NULL, ",.?!;:");
    }
}

void countWords(char words[MAX_SENTENCES][MAX_WORD_LENGTH], int numWords, WordCount counts[MAX_WORDS]) {
    int i;

    for (i = 0; i < numWords; i++) {
        int wordLength = strlen(words[i]);

        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word is too long.\n");
            exit(1);
        }

        counts[i].word[wordLength] = '\0';
        strcpy(counts[i].word, words[i]);
        counts[i].count = 1;
    }
}

void printWordCounts(WordCount counts[MAX_WORDS], int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCES][MAX_WORD_LENGTH];
    WordCount counts[MAX_WORDS];
    int numWords = 0;
    int index = 0;

    printf("Enter a sentence: ");
    fgets(sentence[index], MAX_WORD_LENGTH, stdin);

    while (index < MAX_SENTENCES - 1) {
        readSentence(sentence[index], &index, sentence);
        numWords += strlen(sentence[index]) + 1;
    }

    countWords(sentence, numWords, counts);
    printWordCounts(counts, numWords);

    return 0;
}