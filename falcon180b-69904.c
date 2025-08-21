//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int isWord(char c) {
    return isalpha(c);
}

void addWord(WordCount words[], char word[]) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[0].word, word);
    words[0].count = 1;
}

void printWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strlen(words[i].word) > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char line[1000];
    WordCount words[MAX_WORDS];
    initWords(words);

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char word[MAX_WORD_LENGTH];
        strcpy(word, "");
        int inWord = 0;
        for (int i = 0; i < strlen(line); i++) {
            if (isWord(line[i])) {
                if (!inWord) {
                    inWord = 1;
                    strcat(word, line[i]);
                } else {
                    strcat(word, line[i]);
                }
            } else {
                inWord = 0;
                addWord(words, word);
                strcpy(word, "");
            }
        }
        if (inWord) {
            addWord(words, word);
        }
    }

    printWords(words);

    return 0;
}