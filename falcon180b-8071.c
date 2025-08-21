//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_SENTENCE_LEN 1000
#define MAX_SENTENCES 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORD_LEN; i++) {
        wordCounts[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    const char *wordA = *(const char **)a;
    const char *wordB = *(const char **)b;
    return strcmp(wordA, wordB);
}

void countWords(WordCount *wordCounts, const char *sentence) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        int len = strlen(word);
        if (len > MAX_WORD_LEN) {
            len = MAX_WORD_LEN;
        }
        memcpy(wordCounts[len].word, word, len);
        wordCounts[len].count++;
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount *wordCounts) {
    qsort(wordCounts, MAX_WORD_LEN, sizeof(WordCount), compareWords);
    for (int i = 0; i < MAX_WORD_LEN; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCE_LEN];
    WordCount wordCounts[MAX_WORD_LEN];
    initWordCounts(wordCounts);

    int numSentences = 0;
    while (fgets(sentence, MAX_SENTENCE_LEN, stdin)!= NULL) {
        countWords(wordCounts, sentence);
        numSentences++;
        if (numSentences >= MAX_SENTENCES) {
            break;
        }
    }

    printWordCounts(wordCounts);

    return 0;
}