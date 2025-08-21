//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char *words[MAX_WORDS];
    int numWords = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        words[numWords] = token;
        numWords++;

        if (numWords >= MAX_WORDS) {
            break;
        }

        token = strtok(NULL, " ");
    }

    WordCount wordCounts[MAX_WORDS];
    memset(wordCounts, 0, sizeof(wordCounts));

    for (int i = 0; i < numWords; i++) {
        char *word = words[i];
        int wordLength = strlen(word);

        if (wordLength > 1 && isalpha(word[0]) && isalpha(word[wordLength - 1])) {
            wordCounts[i].word = word;
            wordCounts[i].count++;
        }
    }

    printWordCounts(wordCounts, numWords);

    return 0;
}