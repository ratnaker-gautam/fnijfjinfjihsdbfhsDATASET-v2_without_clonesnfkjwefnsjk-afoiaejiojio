//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 1024

typedef struct {
    char* name;
    char* value;
} token_t;

token_t* tokens = NULL;
int num_tokens = 0;

void tokenize(char* line) {
    char* token = strtok(line, " \t\r\n\"");
    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            exit(1);
        }
        token_t* new_token = malloc(sizeof(token_t));
        new_token->name = strdup(token);
        new_token->value = NULL;
        tokens[num_tokens++] = *new_token;
        token = strtok(NULL, " \t\r\n\"");
    }
}

void cleanup() {
    for (int i = 0; i < num_tokens; i++) {
        free(tokens[i].name);
        if (tokens[i].value!= NULL) {
            free(tokens[i].value);
        }
    }
    free(tokens);
}

int main() {
    FILE* fp = fopen("metadata.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    tokens = malloc(sizeof(token_t) * MAX_TOKENS);
    num_tokens = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        tokenize(line);
    }
    fclose(fp);

    int num_metadata = 0;
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].name, "author") == 0) {
            printf("Author: %s\n", tokens[i].value);
            num_metadata++;
        } else if (strcmp(tokens[i].name, "title") == 0) {
            printf("Title: %s\n", tokens[i].value);
            num_metadata++;
        } else if (strcmp(tokens[i].name, "date") == 0) {
            printf("Date: %s\n", tokens[i].value);
            num_metadata++;
        }
    }
    if (num_metadata == 0) {
        printf("Error: No metadata found\n");
        exit(1);
    }
    cleanup();
    return 0;
}