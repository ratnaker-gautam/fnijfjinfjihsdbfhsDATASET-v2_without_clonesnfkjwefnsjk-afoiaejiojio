//Falcon-180B DATASET v1.0 Category: Data mining ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <float.h>
#include <limits.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

void processWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        return;
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void processSentence(char *sentence) {
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        processWord(token);
        token = strtok(NULL, " ");
    }
}

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w2->word, w1->word);
}

void printWordCounts() {
    qsort(words, numWords, sizeof(WordCount), compareWords);
    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char sentence[MAX_SENTENCE_LENGTH];
    int numSentences = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        processSentence(sentence);
        numSentences++;
    }

    fclose(file);

    printWordCounts();

    return 0;
}