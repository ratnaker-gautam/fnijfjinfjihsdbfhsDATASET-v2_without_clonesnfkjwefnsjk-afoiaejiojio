//Falcon-180B DATASET v1.0 Category: File handling ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000
#define MAX_WORD_LEN 50
#define MAX_TOTAL_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_TOTAL_WORDS; i++) {
        strcpy(wordCounts[i].word, "");
        wordCounts[i].count = 0;
    }
}

void processWord(char *word, WordCount *wordCounts) {
    int len = strlen(word);
    if (len > MAX_WORD_LEN) {
        printf("Error: Word is too long.\n");
        exit(1);
    }

    for (int i = 0; i < MAX_TOTAL_WORDS; i++) {
        if (strcmp(word, wordCounts[i].word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }

    for (int i = 0; i < MAX_TOTAL_WORDS; i++) {
        if (wordCounts[i].count == 0) {
            strcpy(wordCounts[i].word, word);
            wordCounts[i].count = 1;
            return;
        }
    }

    printf("Error: Maximum number of unique words exceeded.\n");
    exit(1);
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_TOTAL_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LEN];
    WordCount wordCounts[MAX_TOTAL_WORDS];

    initWordCounts(wordCounts);

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, inputFile)!= NULL) {
        int len = strlen(line);
        if (line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }

        char *wordStart = line;
        while ((wordStart = strpbrk(wordStart, ",.?!;:\"'"))!= NULL) {
            *wordStart = '\0';
            processWord(wordStart, wordCounts);
            wordStart++;
        }
    }

    fclose(inputFile);

    printWordCounts(wordCounts);

    return 0;
}