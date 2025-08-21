//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void addWord(WordCount *wordCount, char *word) {
    int i;
    for (i = 0; i < wordCount->count; i++) {
        if (strcmp(wordCount[i].word, word) == 0) {
            wordCount[i].count++;
            return;
        }
    }
    strcpy(wordCount[wordCount->count].word, word);
    wordCount[wordCount->count].count = 1;
    wordCount->count++;
}

void printWordCounts(WordCount *wordCount) {
    int i;
    for (i = 0; i < wordCount->count; i++) {
        printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *word;
    WordCount wordCount = {0};

    file = fopen("text.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            addWord(&wordCount, word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printWordCounts(&wordCount);

    return 0;
}