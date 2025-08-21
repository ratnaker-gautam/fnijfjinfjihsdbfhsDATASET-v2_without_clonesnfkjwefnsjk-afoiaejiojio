//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return wc1->count - wc2->count;
}

void readFile(FILE *file, char *text) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            text[i++] = tolower(ch);
        }
    }
    text[i] = '\0';
}

void tokenize(char *text, WordCount *wordCounts) {
    char *token;
    int wordCount = 0;
    for (token = strtok(text, " "); token!= NULL; token = strtok(NULL, " ")) {
        if (wordCount < MAX_WORDS) {
            strcpy(wordCounts[wordCount].word, token);
            wordCounts[wordCount].count = 1;
            wordCount++;
        } else {
            printf("Maximum number of words reached.\n");
            break;
        }
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compare);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char text[MAX_WORD_LENGTH * MAX_WORDS];
    readFile(file, text);
    fclose(file);

    WordCount wordCounts[MAX_WORDS];
    tokenize(text, wordCounts);

    printWordCounts(wordCounts, MAX_WORDS);

    return 0;
}