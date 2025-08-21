//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define HASH_SIZE 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency *words;
    int wordCount;
} Text;

void initText(Text *text) {
    text->words = (WordFrequency *) malloc(MAX_WORDS * sizeof(WordFrequency));
    text->wordCount = 0;
}

void freeText(Text *text) {
    free(text->words);
}

int hash(const char *word) {
    int hashValue = 0;
    while (*word) {
        hashValue = (hashValue * 31 + *word++) % HASH_SIZE;
    }
    return hashValue;
}

void countWords(Text *text, const char *sentence) {
    char *word = strtok(sentence, ",.?!;:");
    while (word!= NULL) {
        int hashIndex = hash(word);
        WordFrequency *wordFrequency = &text->words[hashIndex];
        if (wordFrequency->frequency == 0) {
            strcpy(wordFrequency->word, word);
        }
        wordFrequency->frequency++;
        word = strtok(NULL, ",.?!;:");
    }
}

void printWords(Text *text) {
    for (int i = 0; i < MAX_WORDS; i++) {
        WordFrequency *wordFrequency = &text->words[i];
        if (wordFrequency->frequency > 0) {
            printf("%s: %d\n", wordFrequency->word, wordFrequency->frequency);
        }
    }
}

int main() {
    Text text;
    initText(&text);
    countWords(&text, "Hello world, this is a test of the indexing system. ");
    countWords(&text, "The quick brown fox jumps over the lazy dog. ");
    countWords(&text, "Sphinx of black quartz, judge my vow. ");
    printWords(&text);
    freeText(&text);
    return 0;
}