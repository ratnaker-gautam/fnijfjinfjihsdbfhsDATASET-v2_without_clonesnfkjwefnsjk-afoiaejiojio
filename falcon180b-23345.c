//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initWordCount(WordCount* wc) {
    strcpy(wc->word, "");
    wc->count = 0;
}

void printWordCount(WordCount* wc) {
    printf("%s: %d\n", wc->word, wc->count);
}

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void addWord(WordCount* wc, const char* word) {
    if (strlen(word) > MAX_WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        return;
    }
    if (wc->count >= MAX_NUM_WORDS) {
        printf("Error: Too many words.\n");
        return;
    }
    strcpy(wc->word, word);
    wc->count++;
}

int main() {
    WordCount wc;
    initWordCount(&wc);
    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            addWord(&wc, word);
            word = strtok(NULL, ",.?!;:");
        }
    }
    qsort(wc.word, wc.count, sizeof(WordCount), compareWords);
    for (int i = 0; i < wc.count; i++) {
        printWordCount(&wc.word[i]);
    }
    return 0;
}