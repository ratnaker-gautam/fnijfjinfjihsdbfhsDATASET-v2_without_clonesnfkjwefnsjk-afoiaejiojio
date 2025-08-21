//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

// structure to represent a token
typedef struct {
    char *value;
    int type;
} Token;

// function to split a line into tokens
int split_line(char *line, Token *tokens) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (count >= MAX_TOKENS) {
            printf("Error: Too many tokens on line\n");
            exit(1);
        }
        tokens[count].value = strdup(word);
        tokens[count].type = 0;
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// function to free token memory
void free_tokens(Token *tokens, int count) {
    for (int i = 0; i < count; i++) {
        free(tokens[i].value);
    }
}

// function to print tokens
void print_tokens(Token *tokens, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s ", tokens[i].value);
    }
    printf("\n");
}

// function to parse a resume
void parse_resume(FILE *file) {
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count = split_line(line, tokens);
        if (count > 0) {
            if (tokens[0].type == 0) {
                printf("Name: %s\n", tokens[0].value);
            } else if (tokens[0].type == 1) {
                printf("Email: %s\n", tokens[0].value);
            } else if (tokens[0].type == 2) {
                printf("Phone: %s\n", tokens[0].value);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    parse_resume(file);
    fclose(file);
    return 0;
}