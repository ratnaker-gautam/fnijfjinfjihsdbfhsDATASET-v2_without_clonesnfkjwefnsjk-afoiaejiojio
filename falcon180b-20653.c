//Falcon-180B DATASET v1.0 Category: Educational ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initWords(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

void addWord(Word *words, char *word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        printf("Error: word too long\n");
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

void displayWords(Word *words) {
    printf("Total words: %d\n", MAX_WORDS);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *fp;
    char ch;
    Word words[MAX_WORDS];
    initWords(words);
    printf("Enter filename: ");
    scanf("%s", words[0].word);
    fp = fopen(words[0].word, "r");
    if (fp == NULL) {
        printf("Error: file not found\n");
        exit(1);
    }
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            char word[MAX_WORD_LENGTH];
            int len = 0;
            word[len++] = tolower(ch);
            while ((ch = fgetc(fp))!= EOF && isalpha(ch)) {
                word[len++] = tolower(ch);
            }
            word[len] = '\0';
            addWord(words, word);
        }
    }
    fclose(fp);
    displayWords(words);
    return 0;
}