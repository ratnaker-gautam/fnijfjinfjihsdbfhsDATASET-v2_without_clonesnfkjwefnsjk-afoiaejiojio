//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        words[i].word[i] = '\0';
        words[i].count = 0;
    }
}

void addWord(WordCount words[], char word[]) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        length = MAX_WORD_LENGTH;
    }
    strncpy(words[length - 1].word, word, length);
    words[length - 1].count++;
}

void printWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].count > 0) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char sentence[MAX_SENTENCES][MAX_WORD_LENGTH];
    int sentenceCount = 0;
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount words[MAX_WORD_LENGTH];

    initializeWords(words);

    while (fgets(sentence[sentenceCount], MAX_WORD_LENGTH, stdin)!= NULL) {
        char *token = strtok(sentence[sentenceCount], ",.?!;:");
        while (token!= NULL) {
            if (isalpha(token[0])) {
                strcpy(word, tolower(token));
                addWord(words, word);
            }
            token = strtok(NULL, ",.?!;:");
        }
        sentenceCount++;
    }

    printWords(words);

    return 0;
}