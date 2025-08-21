//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 4096
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} Token;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *token;
    int num_tokens = 0;
    Token tokens[MAX_TOKENS];

    // Open input file
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open input file %s\n", argv[1]);
        exit(1);
    }

    // Read input file and extract metadata
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        token = strtok(line, ": ");
        while (token!= NULL) {
            num_tokens++;
            if (num_tokens >= MAX_TOKENS) {
                fprintf(stderr, "Error: too many metadata tokens\n");
                exit(1);
            }
            tokens[num_tokens].name = strdup(token);
            token = strtok(NULL, ": ");
            if (token == NULL) {
                fprintf(stderr, "Error: missing value for metadata token %s\n", tokens[num_tokens].name);
                exit(1);
            }
            tokens[num_tokens].value = strdup(token);
            token = strtok(NULL, ": ");
        }
    }

    // Print extracted metadata
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }

    // Close input file and exit
    fclose(fp);
    exit(0);
}