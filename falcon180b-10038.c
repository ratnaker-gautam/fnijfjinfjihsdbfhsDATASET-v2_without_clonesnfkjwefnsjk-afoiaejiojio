//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_WORD_LEN 50

typedef struct {
    char *word;
    int count;
} Token;

int main(int argc, char **argv) {
    FILE *fp;
    char line[1000];
    char *delim = " \t\n\r\f.,!?;:\"'()[]{}<>";
    char *word;
    int i, j, k;
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, delim);
        while (word!= NULL) {
            for (i = 0; i < num_tokens; i++) {
                if (strcmp(tokens[i].word, word) == 0) {
                    tokens[i].count++;
                    break;
                }
            }
            if (i == num_tokens) {
                if (num_tokens >= MAX_TOKENS) {
                    printf("Error: too many unique words in file\n");
                    fclose(fp);
                    return 1;
                }
                tokens[num_tokens].word = strdup(word);
                tokens[num_tokens].count = 1;
                num_tokens++;
            }
            word = strtok(NULL, delim);
        }
    }

    fclose(fp);

    for (i = 0; i < num_tokens; i++) {
        printf("%s: %d\n", tokens[i].word, tokens[i].count);
    }

    return 0;
}