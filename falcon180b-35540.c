//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void addWord(WordCount *wordCount, char *word) {
    int i;
    for (i = 0; i < wordCount->count; i++) {
        if (strcmp(word, wordCount->word) == 0) {
            wordCount->count++;
            return;
        }
    }
    strcpy(wordCount->word, word);
    wordCount->count = 1;
}

void printWordCount(WordCount *wordCount, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCount[i].word, wordCount[i].count);
    }
}

int main(int argc, char **argv) {
    char *filename;
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int numWords = 0;
    WordCount wordCount[100];

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 2;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            addWord(wordCount, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWordCount(wordCount, numWords);

    return 0;
}