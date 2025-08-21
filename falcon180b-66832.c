//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; ++i) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char inputText[100000];
    printf("Enter a block of text: ");
    fgets(inputText, sizeof(inputText), stdin);
    inputText[strcspn(inputText, "\n")] = '\0';

    char *words[MAX_WORDS];
    int numWords = 0;
    char *token = strtok(inputText, ",.?!;:\"'");
    while (token!= NULL && numWords < MAX_WORDS) {
        if (strlen(token) > 0) {
            words[numWords++] = token;
        }
        token = strtok(NULL, ",.?!;:\"'");
    }

    WordFrequency wordFrequencies[MAX_WORDS];
    memset(wordFrequencies, 0, sizeof(wordFrequencies));

    for (int i = 0; i < numWords; ++i) {
        char *word = words[i];
        if (isalpha(word[0])) {
            word = tolower(word);
            int j;
            for (j = 0; j < MAX_WORD_LENGTH && word[j]!= '\0'; ++j) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                }
            }
            ++wordFrequencies[i].count;
        }
    }

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}