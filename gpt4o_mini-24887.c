//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_UNIQUE_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isSeparator(char c) {
    return isspace(c) || ispunct(c);
}

int addWord(WordCount *words, int *uniqueCount, const char *word) {
    for(int i = 0; i < *uniqueCount; i++) {
        if(strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return 0; // Word already exists
        }
    }
    // New word
    if(*uniqueCount < MAX_UNIQUE_WORDS) {
        strcpy(words[*uniqueCount].word, word);
        words[*uniqueCount].count = 1;
        (*uniqueCount)++;
        return 1; // New word added
    }
    return -1; // No space for new words
}

void printWordCounts(WordCount *words, int uniqueCount) {
    printf("\nUnique word counts:\n");
    for(int i = 0; i < uniqueCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if(file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordCount words[MAX_UNIQUE_WORDS];
    int uniqueCount = 0;
    char currentWord[MAX_WORD_LENGTH];
    int charCount = 0;

    while(fread(currentWord, sizeof(char), 1, file) == 1) {
        if(isSeparator(currentWord[0])) {
            if(strlen(currentWord) > 0) {
                toLowerCase(currentWord);
                charCount += strlen(currentWord);
                addWord(words, &uniqueCount, currentWord);
                memset(currentWord, 0, sizeof(currentWord));
            }
        } else {
            strncat(currentWord, currentWord, 1);
        }
    }

    // For the last word if there's no separator at the end
    if(strlen(currentWord) > 0) {
        toLowerCase(currentWord);
        charCount += strlen(currentWord);
        addWord(words, &uniqueCount, currentWord);
    }

    fclose(file);

    printf("Total characters: %d\n", charCount);
    printf("Total unique words: %d\n", uniqueCount);
    printWordCounts(words, uniqueCount);

    return 0;
}