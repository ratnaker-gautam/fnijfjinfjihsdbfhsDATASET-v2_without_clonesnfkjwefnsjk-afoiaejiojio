//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int numWords = 0;
    int wordLengths[MAX_WORDS];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        strcpy(words[numWords], token);
        wordLengths[numWords] = strlen(token);
        numWords++;

        if (numWords >= MAX_WORDS) {
            break;
        }

        token = strtok(NULL, " ");
    }

    WordFrequency wordFrequencies[MAX_WORDS];
    memset(wordFrequencies, 0, sizeof(wordFrequencies));

    for (int i = 0; i < numWords; i++) {
        char *word = words[i];
        int wordLength = wordLengths[i];

        if (wordLength == 1) {
            if (isalpha(word[0])) {
                wordFrequencies[i].count++;
            }
        } else {
            for (int j = 0; j < wordLength; j++) {
                if (isalpha(word[j])) {
                    wordFrequencies[i].count++;
                }
            }
        }
    }

    printWordFrequency(wordFrequencies, numWords);

    return 0;
}