//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: interoperable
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

void countWords(char* sentence, WordCount words[]) {
    char* wordStart = sentence;
    while (*wordStart) {
        int isWord = 1;
        while (*wordStart && isalnum(*wordStart)) {
            wordStart++;
        }
        if (wordStart - sentence >= MAX_WORD_LEN) {
            isWord = 0;
        }
        if (isWord) {
            strncpy(words[0].word, sentence, MAX_WORD_LEN);
            words[0].count++;
        }
        sentence = wordStart;
    }
}

void printWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    WordCount words[MAX_WORDS];
    countWords(sentence, words);

    printWords(words);

    return 0;
}