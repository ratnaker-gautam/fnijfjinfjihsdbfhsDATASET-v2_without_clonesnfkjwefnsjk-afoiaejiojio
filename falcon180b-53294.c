//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 512
#define MAX_WORD_SIZE 64
#define MAX_NUM_LINES 100000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

typedef struct {
    char line[MAX_LINE_SIZE];
    int numWords;
    WordCount words[MAX_NUM_LINES];
} LineCount;

void readFile(FILE* file, LineCount* lineCount) {
    char line[MAX_LINE_SIZE];
    int numWords = 0;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            numWords++;
            WordCount* wordCount = lineCount->words + lineCount->numWords;
            if (lineCount->numWords >= MAX_NUM_LINES) {
                printf("Error: Too many lines.\n");
                exit(1);
            }
            strcpy(wordCount->word, word);
            wordCount->count = 1;
            word = strtok(NULL, " ");
        }
        lineCount->numWords++;
        if (lineCount->numWords >= MAX_NUM_LINES) {
            printf("Error: Too many words.\n");
            exit(1);
        }
    }
}

void printWordCounts(LineCount* lineCount) {
    printf("Word Counts:\n");
    printf("---------------------\n");
    for (int i = 0; i < lineCount->numWords; i++) {
        WordCount* wordCount = lineCount->words + i;
        printf("%s: %d\n", wordCount->word, wordCount->count);
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    LineCount lineCount = {0};
    readFile(file, &lineCount);
    fclose(file);

    printf("Line Counts:\n");
    printf("---------------------\n");
    for (int i = 0; i < lineCount.numWords; i++) {
        WordCount* wordCount = lineCount.words + i;
        printf("%s: %d\n", wordCount->word, wordCount->count);
    }

    return 0;
}