//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LEN 64

typedef struct {
    char *name;
    int value;
} token_t;

char *filename = "metadata.txt";
FILE *fp;
char line[MAX_TOKEN_LEN];
char *tokens[MAX_TOKENS];
int num_tokens = 0;

int is_valid_token(char *token) {
    if (strlen(token) == 0) {
        return 0;
    }
    for (int i = 0; i < strlen(token); i++) {
        if (!isalnum(token[i])) {
            return 0;
        }
    }
    return 1;
}

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens!\n");
        exit(1);
    }
    tokens[num_tokens] = token;
    num_tokens++;
}

void extract_metadata() {
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (is_valid_token(token)) {
                add_token(token);
            }
            token = strtok(NULL, " \t\n\r\f");
        }
    }
    fclose(fp);
}

void print_metadata() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s\n", tokens[i]);
    }
}

int main() {
    extract_metadata();
    print_metadata();
    return 0;
}