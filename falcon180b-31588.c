//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 20

typedef struct {
    char *token;
    int value;
} token_t;

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *word;
    int count = 0;
    token_t tokens[MAX_TOKENS];

    fp = fopen("program.c", "r");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        word = strtok(line, ",.(){}[];<>");

        while (word!= NULL) {
            if (count >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                exit(1);
            }

            tokens[count].token = word;
            tokens[count].value = 0;

            if (strcmp(word, "int") == 0) {
                tokens[count].value = 1;
            } else if (strcmp(word, "float") == 0) {
                tokens[count].value = 2;
            } else if (strcmp(word, "char") == 0) {
                tokens[count].value = 3;
            } else if (strcmp(word, "double") == 0) {
                tokens[count].value = 4;
            } else if (strcmp(word, "long") == 0) {
                tokens[count].value = 5;
            }

            count++;

            word = strtok(NULL, ",.(){}[];<>");
        }
    }

    fclose(fp);

    printf("Tokens:\n");

    for (int i = 0; i < count; i++) {
        printf("%s (%d)\n", tokens[i].token, tokens[i].value);
    }

    return 0;
}