//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

int main(int argc, char* argv[]) {
    FILE* fp;
    char line[1024];
    char* token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if(argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if(fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while(fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while(token!= NULL) {
            if(numWords >= MAX_WORDS) {
                printf("Error: maximum number of words (%d) exceeded\n", MAX_WORDS);
                fclose(fp);
                return 1;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Total number of words: %d\n", numWords);

    for(i=0; i<numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}