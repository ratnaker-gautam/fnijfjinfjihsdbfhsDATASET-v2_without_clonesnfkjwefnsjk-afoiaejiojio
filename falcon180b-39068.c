//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000
#define MAX_TOKEN_LENGTH 100

char *tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens++] = token;
}

void process_line(char *line) {
    char *token;
    int i = 0;
    while ((token = strtok(line, " \t\r\n"))!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Error: Too many tokens.\n");
            exit(1);
        }
        add_token(token);
        i++;
    }
}

void print_tokens() {
    int i;
    for (i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i]);
    }
    printf("\n");
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LENGTH];
    char *filename = "resume.txt";

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'.\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_TOKEN_LENGTH, fp)!= NULL) {
        process_line(line);
    }

    fclose(fp);
    print_tokens();

    return 0;
}