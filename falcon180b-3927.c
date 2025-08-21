//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCount(WordCount *wordCount) {
    wordCount->count = 0;
    strcpy(wordCount->word, "");
}

bool isValidWord(char *word) {
    int length = strlen(word);
    if (length == 0) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        char c = tolower(word[i]);
        if (!isalpha(c)) {
            return false;
        }
    }
    return true;
}

void updateWordCount(WordCount *wordCount, char *word) {
    if (isValidWord(word)) {
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: Word \"%s\" is too long.\n", word);
            return;
        }
        strcpy(wordCount->word, word);
        wordCount->count++;
    }
}

void displayWordCount(WordCount *wordCount) {
    if (wordCount->count == 0) {
        printf("No words found.\n");
        return;
    }
    printf("Word: %s\n", wordCount->word);
    printf("Count: %d\n", wordCount->count);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    char word[MAX_WORD_LENGTH + 1];
    WordCount wordCount;
    int wordCountIndex = 0;

    initializeWordCount(&wordCount);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        int length = strlen(line);
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (wordCountIndex >= MAX_WORD_COUNT) {
                printf("Error: Maximum number of words reached.\n");
                break;
            }
            strcpy(word, token);
            updateWordCount(&wordCount, word);
            token = strtok(NULL, ",.?!;:");
            wordCountIndex++;
        }
    }

    fclose(file);

    displayWordCount(&wordCount);

    return 0;
}