//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i = 0;
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, 1000, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                break;
            }
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].count);
    }

    return 0;
}