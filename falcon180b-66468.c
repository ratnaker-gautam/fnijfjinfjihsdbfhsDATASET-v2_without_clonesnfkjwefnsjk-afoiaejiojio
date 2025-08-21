//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int compareWords(const void* a, const void* b) {
    WordCount* wordCountA = (WordCount*)a;
    WordCount* wordCountB = (WordCount*)b;
    return strcmp(wordCountA->word, wordCountB->word);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    char line[1000];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* wordStart = line;
        while (isspace(*wordStart) && *wordStart!= '\n') {
            wordStart++;
        }
        if (*wordStart == '\n') {
            continue;
        }
        char* wordEnd = wordStart;
        while (isAlpha(*wordEnd)) {
            wordEnd++;
        }
        int wordLength = wordEnd - wordStart;
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }
        strncpy(words[numWords].word, wordStart, wordLength);
        words[numWords].word[wordLength] = '\0';
        numWords++;
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words in file.\n");
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    qsort(words, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    return 0;
}