//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

typedef struct {
    int numWords;
    WordFreq words[MAX_WORDS];
} TextSummary;

int compareWords(const void *a, const void *b) {
    const WordFreq *w1 = a;
    const WordFreq *w2 = b;
    if (w1->freq > w2->freq) {
        return -1;
    } else if (w1->freq < w2->freq) {
        return 1;
    } else {
        return 0;
    }
}

void buildSummary(char *text, TextSummary *summary) {
    char word[MAX_WORD_LEN];
    int wordLen;
    int numWords = 0;

    char *token = strtok(text, ",.?!;:\"'");
    while (token!= NULL) {
        wordLen = strlen(token);
        if (wordLen > MAX_WORD_LEN - 1) {
            wordLen = MAX_WORD_LEN - 1;
        }
        strncpy(word, token, wordLen);
        word[wordLen] = '\0';

        WordFreq *existingWord = NULL;
        WordFreq *newWord = NULL;
        if (numWords == 0) {
            newWord = &summary->words[numWords];
            newWord->word[0] = '\0';
            newWord->freq = 0;
            numWords++;
        } else {
            existingWord = bsearch(word, summary->words, numWords, sizeof(WordFreq), compareWords);
            if (existingWord == NULL) {
                newWord = &summary->words[numWords];
                newWord->word[0] = '\0';
                newWord->freq = 0;
                numWords++;
            } else {
                existingWord->freq++;
            }
        }
    }

    qsort(summary->words, numWords, sizeof(WordFreq), compareWords);
}

void printSummary(TextSummary *summary) {
    int topN = 10;
    printf("Top %d words:\n", topN);
    for (int i = 0; i < topN && i < summary->numWords; i++) {
        printf("%s: %d\n", summary->words[i].word, summary->words[i].freq);
    }
}

int main() {
    char text[1000000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    TextSummary summary;
    buildSummary(text, &summary);
    printSummary(&summary);

    return 0;
}