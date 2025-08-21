//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 200

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH + 1];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWords = 0;
    char *token = strtok(sentence, " \t\n\r\f\v.,?!;:");
    while (token!= NULL) {
        if (numWords >= MAX_WORD_LENGTH) {
            printf("Error: too many words in sentence.\n");
            return 1;
        }
        strcpy(wordCounts[numWords].word, token);
        numWords++;
        token = strtok(NULL, " \t\n\r\f\v.,?!;:");
    }

    for (int i = 0; i < numWords; i++) {
        wordCounts[i].count = 1;
    }

    char word[MAX_WORD_LENGTH + 1];
    strcpy(word, wordCounts[0].word);
    for (int i = 1; i < numWords; i++) {
        if (strcmp(word, wordCounts[i].word) == 0) {
            wordCounts[i].count = wordCounts[0].count;
        } else {
            wordCounts[i].count = 1;
            strcpy(word, wordCounts[i].word);
        }
    }

    printWordCounts(wordCounts, numWords);

    return 0;
}