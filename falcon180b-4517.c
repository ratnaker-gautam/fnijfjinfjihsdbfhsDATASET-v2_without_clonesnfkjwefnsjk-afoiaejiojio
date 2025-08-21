//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_WORD_LENGTH 32
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s logfile\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening logfile\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        int wordIndex = 0;
        char *token = strtok(line, " \t\r\n\f\v");

        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_LENGTH);
            word[MAX_WORD_LENGTH - 1] = '\0';

            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            if (strcmp(word, "")!= 0) {
                int j;
                for (j = 0; j < numWords; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        words[j].count++;
                        break;
                    }
                }

                if (j == numWords) {
                    strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                    words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                    words[numWords].count = 1;
                    numWords++;
                }
            }

            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);

    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}