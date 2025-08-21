//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        exit(2);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORD_COUNT) {
                fprintf(stderr, "Maximum word count exceeded\n");
                exit(3);
            }

            if (strlen(word) > MAX_WORD_LENGTH) {
                fprintf(stderr, "Word length exceeds maximum allowed length\n");
                exit(4);
            }

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    fprintf(stderr, "Invalid character in word\n");
                    exit(5);
                }
            }

            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}