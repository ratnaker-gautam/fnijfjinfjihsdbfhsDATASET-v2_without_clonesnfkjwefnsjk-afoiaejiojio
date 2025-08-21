//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 255
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

bool isWord(char *word) {
    int i = 0;
    while (i < strlen(word)) {
        if (!isalpha(word[i])) {
            return false;
        }
        i++;
    }
    return true;
}

void addWord(WordCount *wordCounts, char *word) {
    int i = 0;
    while (i < MAX_WORDS) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
        i++;
    }
    strcpy(wordCounts[i].word, word);
    wordCounts[i].count = 1;
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    char word[MAX_WORD_LENGTH];
    char *token = NULL;
    size_t len = 0;
    while ((token = strtok_r(NULL, ",.!?;:\"'", &len))!= NULL) {
        if (len > 0) {
            strncpy(word, token, len);
            word[len] = '\0';
            if (isWord(word)) {
                addWord(wordCounts, word);
            }
        }
    }

    fclose(file);

    printWordCounts(wordCounts, numWords);

    return 0;
}