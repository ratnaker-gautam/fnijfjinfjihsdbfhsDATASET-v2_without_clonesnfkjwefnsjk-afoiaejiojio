//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VAR 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char name[MAX_TOKEN_LENGTH];
    int value;
} Variable;

Variable vars[MAX_VAR];
int var_count = 0;

// Function prototypes
void parseInput(char *input);
void parseDeclaration(char **tokens, int *index);
void parseAssignment(char **tokens, int *index);
int parseExpression(char **tokens, int *index);
void trimWhitespace(char *str);
char **tokenize(char *input, int *token_count);
int lookupVariable(char *name);
void assignVariable(char *name, int value);
void printVariable(char *name);

// Main function
int main() {
    char input[256];

    printf("Simple C-like Syntax Parser\nEnter your code below (type 'exit' to quit):\n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        trimWhitespace(input);
        
        if (strcmp(input, "exit") == 0) {
            break;
        }
        
        parseInput(input);
    }

    return 0;
}

// Parses the user input
void parseInput(char *input) {
    int token_count = 0;
    char **tokens = tokenize(input, &token_count);

    for (int i = 0; i < token_count; i++) {
        if (strcmp(tokens[i], "int") == 0) {
            parseDeclaration(tokens, &i);
        } else {
            parseAssignment(tokens, &i);
        }
    }

    for (int i = 0; i < token_count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

// Parses a variable declaration
void parseDeclaration(char **tokens, int *index) {
    (*index)++; // Move to variable name
    if (*index < MAX_VAR && isalpha(tokens[*index][0])) {
        char var_name[MAX_TOKEN_LENGTH];
        strcpy(var_name, tokens[*index]);
        assignVariable(var_name, 0);
        (*index)++; // Move to semicolon
    }
}

// Parses an assignment statement
void parseAssignment(char **tokens, int *index) {
    char var_name[MAX_TOKEN_LENGTH];
    strcpy(var_name, tokens[*index]);
    (*index)++; // Move to equals sign

    if (strcmp(tokens[*index], "=") == 0) {
        (*index)++; // Move to expression
        int value = parseExpression(tokens, index);
        assignVariable(var_name, value);
    }
}

// Parses an expression (supports simple addition only)
int parseExpression(char **tokens, int *index) {
    int value = 0;

    // Read the first operand
    if (isdigit(tokens[*index][0])) {
        value = atoi(tokens[*index]);
        (*index)++;
    } else {
        value = lookupVariable(tokens[*index]);
        (*index)++;
    }

    // Check for + operator and read next operand
    while (*index < MAX_VAR && strcmp(tokens[*index], "+") == 0) {
        (*index)++; // Move to next operand
        if (isdigit(tokens[*index][0])) {
            value += atoi(tokens[*index]);
            (*index)++;
        } else {
            value += lookupVariable(tokens[*index]);
            (*index)++;
        }
    }

    return value;
}

// Trims whitespace from the beginning and end of a string
void trimWhitespace(char *str) {
    char *end;

    while (isspace(*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;

    *(end + 1) = 0;
}

// Tokenize the input string
char **tokenize(char *input, int *token_count) {
    char **tokens = malloc(MAX_VAR * sizeof(char *));
    char *token;
    
    token = strtok(input, " ;+");
    *token_count = 0;

    while (token != NULL) {
        tokens[*token_count] = malloc(strlen(token) + 1);
        strcpy(tokens[*token_count], token);
        (*token_count)++;
        token = strtok(NULL, " ;+");
    }

    return tokens;
}

// Looks up a variable by name
int lookupVariable(char *name) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(vars[i].name, name) == 0) {
            return vars[i].value;
        }
    }
    printf("Error: Variable '%s' not declared\n", name);
    return 0; // Return 0 if not found
}

// Assigns a value to a variable
void assignVariable(char *name, int value) {
    for (int i = 0; i < var_count; i++) {
        if (strcmp(vars[i].name, name) == 0) {
            vars[i].value = value;
            return;
        }
    }
    // Add new variable if not found
    if (var_count < MAX_VAR) {
        strcpy(vars[var_count].name, name);
        vars[var_count].value = value;
        var_count++;
    }
}

// Print the value of a variable
void printVariable(char *name) {
    int value = lookupVariable(name);
    printf("%s = %d\n", name, value);
}