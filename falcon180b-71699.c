//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

char *tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *str) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens!\n");
        exit(1);
    }
    tokens[num_tokens++] = str;
}

int main() {
    char input[MAX_TOKEN_LEN];
    char *token;
    FILE *fp;
    int i;

    // Read input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read each line and tokenize
    while (fgets(input, MAX_TOKEN_LEN, fp)!= NULL) {
        token = strtok(input, " ");
        while (token!= NULL) {
            add_token(token);
            token = strtok(NULL, " ");
        }
    }

    // Close input file
    fclose(fp);

    // Write output file
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    // Write each token
    for (i = 0; i < num_tokens; i++) {
        fprintf(fp, "%s\n", tokens[i]);
    }

    // Close output file
    fclose(fp);

    return 0;
}