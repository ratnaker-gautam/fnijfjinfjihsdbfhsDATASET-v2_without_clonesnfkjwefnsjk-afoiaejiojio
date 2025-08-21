//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS][50];
    int count;
} Sentiment;

Sentiment sentiments[100];

void initSentiments() {
    int i;
    for (i = 0; i < 100; i++) {
        sentiments[i].count = 0;
        strcpy(sentiments[i].word[0], "");
    }
}

void addWord(char* word) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(sentiments[i].word[0], word) == 0) {
            sentiments[i].count++;
            return;
        }
    }
    strcpy(sentiments[0].word[0], word);
    sentiments[0].count = 1;
}

void printSentiments() {
    int i;
    for (i = 0; i < 100; i++) {
        if (sentiments[i].count > 0) {
            printf("%s: %d\n", sentiments[i].word[0], sentiments[i].count);
        }
    }
}

int main() {
    char sentence[100];
    char word[50];
    int i = 0;
    int j = 0;
    initSentiments();

    while (fgets(sentence, sizeof(sentence), stdin)!= NULL) {
        char* token = strtok(sentence, " ");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                strcpy(word, token);
                addWord(word);
            }
            token = strtok(NULL, " ");
        }
    }

    printSentiments();

    return 0;
}