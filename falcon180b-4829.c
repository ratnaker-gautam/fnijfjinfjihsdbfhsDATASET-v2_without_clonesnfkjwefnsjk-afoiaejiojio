//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOCABULARY 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency vocabulary[MAX_VOCABULARY];
    int numWords;
} Vocabulary;

void initVocabulary(Vocabulary *vocab) {
    memset(vocab, 0, sizeof(Vocabulary));
}

int compareWords(const void *a, const void *b) {
    const WordFrequency *w1 = a;
    const WordFrequency *w2 = b;
    return strcmp(w1->word, w2->word);
}

void addWord(Vocabulary *vocab, const char *word) {
    WordFrequency *w = NULL;
    for (int i = 0; i < vocab->numWords; i++) {
        if (strcmp(vocab->vocabulary[i].word, word) == 0) {
            w = &vocab->vocabulary[i];
            break;
        }
    }
    if (w == NULL) {
        if (vocab->numWords >= MAX_VOCABULARY) {
            printf("Error: Vocabulary is full\n");
            exit(1);
        }
        w = &vocab->vocabulary[vocab->numWords++];
        strncpy(w->word, word, MAX_WORD_LENGTH);
        w->word[MAX_WORD_LENGTH - 1] = '\0';
        w->frequency = 1;
    } else {
        w->frequency++;
    }
}

void sortVocabulary(Vocabulary *vocab) {
    qsort(vocab->vocabulary, vocab->numWords, sizeof(WordFrequency), compareWords);
}

void printVocabulary(Vocabulary *vocab) {
    for (int i = 0; i < vocab->numWords; i++) {
        printf("%s %d\n", vocab->vocabulary[i].word, vocab->vocabulary[i].frequency);
    }
}

int main() {
    Vocabulary vocab;
    initVocabulary(&vocab);
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        addWord(&vocab, word);
    }
    sortVocabulary(&vocab);
    printVocabulary(&vocab);
    return 0;
}