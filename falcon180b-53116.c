//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void InitializeWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
        strcpy(wordCounts[i].word, "");
    }
}

void UpdateWordCounts(WordCount* wordCounts, char* word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count == 0) {
            strcpy(wordCounts[i].word, word);
            wordCounts[i].count = 1;
            return;
        }
    }
}

void PrintWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int isWord(char* word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    InitializeWordCounts(wordCounts);

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (isWord(word)) {
                UpdateWordCounts(wordCounts, word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    PrintWordCounts(wordCounts);

    return 0;
}