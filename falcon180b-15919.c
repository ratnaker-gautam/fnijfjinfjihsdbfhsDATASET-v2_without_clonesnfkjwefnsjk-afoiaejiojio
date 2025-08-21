//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 100

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *token;
    int i, j;
    WordCount words[MAX_TOKENS];
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            i = 0;
            while (i < num_words && strcasecmp(words[i].word, token)!= 0) {
                i++;
            }
            if (i == num_words) {
                if (num_words >= MAX_TOKENS - 1) {
                    printf("Too many words, cannot add '%s'\n", token);
                } else {
                    words[num_words].word = strdup(token);
                    words[num_words].count = 1;
                    num_words++;
                }
            } else {
                words[i].count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Total words: %d\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}