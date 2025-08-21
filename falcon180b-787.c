//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 500
#define MAX_NUM_WORDS 100
#define MAX_NUM_LINES 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char line[MAX_LINE_LEN];
    int numWords;
    WordCount words[MAX_NUM_WORDS];
} LineInfo;

typedef struct {
    int numLines;
    LineInfo lines[MAX_NUM_LINES];
} EbookInfo;

void readEbook(FILE *fp, EbookInfo *ebook) {
    char line[MAX_LINE_LEN];
    int lineNum = 0;
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (lineNum >= MAX_NUM_LINES) {
            printf("Error: too many lines in ebook.\n");
            exit(1);
        }
        int wordCount = 0;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL && wordCount < MAX_NUM_WORDS) {
            int len = strlen(token);
            if (len > MAX_WORD_LEN) {
                printf("Error: word too long in ebook.\n");
                exit(1);
            }
            strcpy(ebook->lines[lineNum].words[wordCount].word, token);
            ebook->lines[lineNum].words[wordCount].count = 1;
            wordCount++;
            token = strtok(NULL, ",.?!;:");
        }
        ebook->lines[lineNum].numWords = wordCount;
        lineNum++;
    }
    ebook->numLines = lineNum;
}

void printEbookStats(EbookInfo *ebook) {
    printf("Total lines: %d\n", ebook->numLines);
    for (int i = 0; i < ebook->numLines; i++) {
        printf("Line %d: %s\n", i+1, ebook->lines[i].line);
        printf("Word count: ");
        for (int j = 0; j < ebook->lines[i].numWords; j++) {
            printf("%s (%d)", ebook->lines[i].words[j].word, ebook->lines[i].words[j].count);
            if (j!= ebook->lines[i].numWords-1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

int main() {
    FILE *fp;
    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open ebook file.\n");
        exit(1);
    }
    EbookInfo ebook;
    readEbook(fp, &ebook);
    fclose(fp);
    printEbookStats(&ebook);
    return 0;
}