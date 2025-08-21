//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char* word;
    int count;
} WordCount;

int main(int argc, char** argv) {
    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[1000];
    char* token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " \n\t");
        while (token!= NULL) {
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (numWords >= MAX_WORDS) {
                printf("Too many words\n");
                break;
            }

            words[numWords].word = strdup(token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, " \n\t");
        }
    }

    fclose(fp);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}