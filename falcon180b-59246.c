//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char delimiter[] = ",.?!;:\n";
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;

    if (argc == 1) {
        fp = stdin;
    } else {
        fp = fopen(argv[1], "r");
        if (fp == NULL) {
            printf("Error: Could not open file %s\n", argv[1]);
            exit(1);
        }
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, delimiter);
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords == MAX_NUM_WORDS) {
                    printf("Error: Too many unique words\n");
                    exit(1);
                }
                strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, delimiter);
        }
    }

    if (fp!= stdin) {
        fclose(fp);
    }

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}