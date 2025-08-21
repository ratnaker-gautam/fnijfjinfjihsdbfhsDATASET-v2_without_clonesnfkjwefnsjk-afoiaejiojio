//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 64

// Function prototypes
void parse_line(char *line);
void tokenize(char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH], int *token_count);
void process_tokens(char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH], int token_count);
void print_welcome_message();
void print_menu();

int main() {
    char line[MAX_LEN];
    
    print_welcome_message();

    while (1) {
        print_menu();
        printf("Input a C syntax line (or type 'exit' to quit): ");
        fgets(line, MAX_LEN, stdin);

        // Remove the newline character from the input
        line[strcspn(line, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(line, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        parse_line(line);
    }

    return 0;
}

void print_welcome_message() {
    printf("**********************************\n");
    printf("   Welcome to C Syntax Parser!   \n");
    printf("**********************************\n");
    printf("Parse your C code lines with ease!\n");
}

void print_menu() {
    printf("\n");
    printf("----------- Menu -----------\n");
    printf("1. Enter a line of C code.\n");
    printf("2. Type 'exit' to terminate the program.\n");
    printf("----------------------------\n");
}

void parse_line(char *line) {
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int token_count = 0;

    // Tokenize the input line
    tokenize(line, tokens, &token_count);

    // Process the tokens
    process_tokens(tokens, token_count);
}

void tokenize(char *line, char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH], int *token_count) {
    char *token;
    *token_count = 0;

    // Tokenize the line based on whitespace
    token = strtok(line, " ");
    while (token != NULL && *token_count < MAX_TOKENS) {
        strncpy(tokens[*token_count], token, MAX_TOKEN_LENGTH);
        tokens[*token_count][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null-termination
        (*token_count)++;
        token = strtok(NULL, " ");
    }
}

void process_tokens(char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH], int token_count) {
    printf("You entered the following tokens:\n");
    
    for (int i = 0; i < token_count; i++) {
        printf("Token %d: %s\n", i + 1, tokens[i]);
        
        // Simple processing of tokens based on type 
        if (strcmp(tokens[i], "int") == 0) {
            printf(" -> This is a data type!\n");
        } else if (strcmp(tokens[i], "return") == 0) {
            printf(" -> This is a return statement!\n");
        } else if (strcmp(tokens[i], "{") == 0) {
            printf(" -> Opening curly brace!\n");
        } else if (strcmp(tokens[i], "}") == 0) {
            printf(" -> Closing curly brace!\n");
        } else if (strchr(tokens[i], ';')) {
            printf(" -> This is a statement terminator!\n");
        } else {
            printf(" -> Unrecognized token.\n");
        }
    }
}