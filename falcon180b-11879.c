//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *p = strtok(line, " \t\n\r\f");
        while (p!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words in file\n");
                exit(1);
            }
            strcpy(words[numWords].word, p);
            words[numWords].count = 1;
            numWords++;
            p = strtok(NULL, " \t\n\r\f");
        }
    }

    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    fclose(fp);
    return 0;
}