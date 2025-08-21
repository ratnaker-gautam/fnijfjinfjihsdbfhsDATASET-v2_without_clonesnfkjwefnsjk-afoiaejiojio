//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        memset(&wordCounts[i], 0, sizeof(WordCount));
    }
}

void updateWordCount(WordCount *wordCounts, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        len = MAX_WORD_LEN;
    }
    for (int i = 0; i < len; i++) {
        word[i] = tolower(word[i]);
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            break;
        }
    }
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LEN];
    WordCount wordCounts[MAX_WORDS];
    initWordCounts(wordCounts);

    while (fgets(input, MAX_WORD_LEN, stdin)!= NULL) {
        char *word = strtok(input, " \t\r\n\f\v");
        while (word!= NULL) {
            updateWordCount(wordCounts, word);
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    printWordCounts(wordCounts);

    return 0;
}