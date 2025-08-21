//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_TOKENS 1000

// Token structure
typedef struct {
    char *value;
    int type;
} Token;

// Function to split a line into tokens
void split_line(char *line, Token *tokens) {
    int num_tokens = 0;
    char *token_start = line;
    while (*token_start!= '\0' && num_tokens < MAX_TOKENS) {
        if (isspace(*token_start)) {
            *token_start = '\0';
            token_start++;
        } else {
            tokens[num_tokens].value = token_start;
            while (*token_start!= '\0' &&!isspace(*token_start)) {
                token_start++;
            }
            *token_start = '\0';
            tokens[num_tokens].type = atoi(tokens[num_tokens].value);
            num_tokens++;
            token_start++;
        }
    }
}

// Function to print a token
void print_token(Token token) {
    printf("%s\n", token.value);
}

// Function to print all tokens
void print_tokens(Token *tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        print_token(tokens[i]);
    }
}

// Main function
int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Token tokens[MAX_TOKENS];
    int num_tokens = 0;

    // Open the resume file
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open resume file.\n");
        return 1;
    }

    // Read each line of the resume file
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        split_line(line, tokens);
        num_tokens = 0;
        while (tokens[num_tokens].value!= NULL) {
            num_tokens++;
        }
        print_tokens(tokens, num_tokens);
    }

    // Close the resume file
    fclose(fp);

    return 0;
}