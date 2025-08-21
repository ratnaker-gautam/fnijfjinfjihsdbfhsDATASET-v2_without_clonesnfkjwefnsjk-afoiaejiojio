//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void Initialize(Word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }
}

int CompareWords(const char *word1, const char *word2) {
    int len1 = strlen(word1);
    int len2 = strlen(word2);
    int minLen = len1 < len2? len1 : len2;
    int i;
    for (i = 0; i < minLen; i++) {
        if (tolower(word1[i])!= tolower(word2[i])) {
            return 1;
        }
    }
    return 0;
}

void AddWord(Word *words, const char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (strcmp(words[0].word, "") == 0) {
        strcpy(words[0].word, word);
        words[0].count = 1;
    } else {
        strcpy(words[MAX_WORDS - 1].word, word);
        words[MAX_WORDS - 1].count = 1;
    }
}

void PrintWords(Word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    Word words[MAX_WORDS];
    Initialize(words);
    printf("Enter text: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    word = strtok(input, " ");
    while (word!= NULL) {
        AddWord(words, word);
        word = strtok(NULL, " ");
    }
    PrintWords(words);
    return 0;
}