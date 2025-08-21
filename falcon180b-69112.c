//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*) a;
    const WordCount* wordB = (const WordCount*) b;

    return strcmp(wordA->word, wordB->word);
}

void countWords(char* text) {
    char* word = strtok(text, ",.?!;:\"'");
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in text.\n");
            exit(1);
        }

        int len = strlen(word);
        if (len > MAX_WORD_LEN) {
            printf("Warning: Word \"%s\" is too long and will be truncated.\n", word);
            len = MAX_WORD_LEN - 1;
        }

        strncpy(words[numWords].word, word, len);
        words[numWords].word[len] = '\0';
        words[numWords].count = 1;

        word = strtok(NULL, ",.?!;:\"'");
        numWords++;
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[1000000];

    printf("Enter text to count words:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text);

    return 0;
}