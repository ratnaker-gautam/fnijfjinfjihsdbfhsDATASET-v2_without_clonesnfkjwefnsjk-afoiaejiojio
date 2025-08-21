//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD 64
#define MAX_FILE 100

typedef struct {
    char word[MAX_WORD];
    int count;
} WordCount;

typedef struct {
    char filename[MAX_FILE];
    WordCount words[MAX_WORD];
    int numWords;
} FileInfo;

void initWordCount(WordCount *wc) {
    memset(wc, 0, sizeof(WordCount));
}

void initFileInfo(FileInfo *fi) {
    memset(fi, 0, sizeof(FileInfo));
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s logfile.txt\n", argv[0]);
        return 1;
    }

    char line[MAX_LINE];
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int numLines = 0;
    while (fgets(line, MAX_LINE, fp)!= NULL) {
        numLines++;
    }

    rewind(fp);

    FileInfo fileInfo;
    initFileInfo(&fileInfo);

    char *word = strtok(line, " ");
    while (word!= NULL) {
        WordCount wc;
        initWordCount(&wc);
        strcpy(wc.word, word);
        fileInfo.words[fileInfo.numWords++] = wc;
        word = strtok(NULL, " ");
    }

    qsort(fileInfo.words, fileInfo.numWords, sizeof(WordCount), compareWords);

    printf("Total lines: %d\n", numLines);
    printf("Unique words: %d\n", fileInfo.numWords);

    for (int i = 0; i < fileInfo.numWords; i++) {
        printf("%s: %d\n", fileInfo.words[i].word, fileInfo.words[i].count);
    }

    fclose(fp);
    return 0;
}