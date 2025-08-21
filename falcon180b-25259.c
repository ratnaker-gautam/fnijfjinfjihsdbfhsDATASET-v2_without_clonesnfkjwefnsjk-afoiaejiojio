//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: thoughtful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>
#include<stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;

    fp = fopen("input.txt", "r");
    if(fp == NULL) {
        printf("Error opening file!\n");
        exit(0);
    }

    while(fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *token = strtok(line, ",.?!;:");
        while(token!= NULL) {
            if(numWords >= MAX_WORDS) {
                printf("Error: Too many words!\n");
                exit(0);
            }
            if(strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word too long!\n");
                exit(0);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    for(i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}