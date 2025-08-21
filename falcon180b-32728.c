//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 3) {
        printf("Usage: %s <text file> <spam file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening text file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v,.!?;:");
        while (token!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (numWords == MAX_WORDS) {
                printf("Warning: Maximum number of words reached\n");
                break;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\r\n\f\v,.!?;:");
        }
    }

    fclose(fp);

    fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("Error opening spam file: %s\n", argv[2]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\r\n\f\v,.!?;:");
        while (token!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            token = strtok(NULL, " \t\r\n\f\v,.!?;:");
        }
    }

    fclose(fp);

    for (int i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}