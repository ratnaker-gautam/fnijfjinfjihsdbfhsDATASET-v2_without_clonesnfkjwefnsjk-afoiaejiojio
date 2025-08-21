//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000
#define MAX_WORDS 5000
#define MAX_LINES 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char line[MAX_LINE_LEN];
    int lineNumber;
} Line;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
    Line lines[MAX_LINES];
    int numLines;
} Ebook;

void initEbook(Ebook* ebook) {
    ebook->numWords = 0;
    ebook->numLines = 0;
}

void addWord(Ebook* ebook, char* word) {
    int i;
    for (i = 0; i < ebook->numWords; i++) {
        if (strcmp(ebook->words[i].word, word) == 0) {
            ebook->words[i].count++;
            return;
        }
    }
    if (ebook->numWords >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    strcpy(ebook->words[ebook->numWords].word, word);
    ebook->words[ebook->numWords].count = 1;
    ebook->numWords++;
}

void addLine(Ebook* ebook, char* line, int lineNumber) {
    if (ebook->numLines >= MAX_LINES) {
        printf("Error: Too many lines.\n");
        exit(1);
    }
    strcpy(ebook->lines[ebook->numLines].line, line);
    ebook->lines[ebook->numLines].lineNumber = lineNumber;
    ebook->numLines++;
}

void printWords(Ebook* ebook) {
    int i;
    for (i = 0; i < ebook->numWords; i++) {
        printf("%s: %d\n", ebook->words[i].word, ebook->words[i].count);
    }
}

void printLines(Ebook* ebook) {
    int i;
    for (i = 0; i < ebook->numLines; i++) {
        printf("%d: %s\n", ebook->lines[i].lineNumber, ebook->lines[i].line);
    }
}

int main() {
    Ebook ebook;
    initEbook(&ebook);
    char line[MAX_LINE_LEN];
    int lineNumber = 1;
    while (fgets(line, MAX_LINE_LEN, stdin)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            addWord(&ebook, word);
            word = strtok(NULL, ",.?!;:");
        }
        addLine(&ebook, line, lineNumber);
        lineNumber++;
    }
    printWords(&ebook);
    printLines(&ebook);
    return 0;
}