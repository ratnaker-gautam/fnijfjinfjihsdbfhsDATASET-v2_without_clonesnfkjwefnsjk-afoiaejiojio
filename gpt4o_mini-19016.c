//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_EXPR_LENGTH 256
#define MAX_VAR_LENGTH 32
#define MAX_VARS 100

typedef enum {
    TOKEN_NUM,
    TOKEN_VAR,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MUL,
    TOKEN_DIV,
    TOKEN_ASSIGN,
    TOKEN_SEMI,
    TOKEN_EOF,
    TOKEN_INVALID
} TokenType;

typedef struct {
    TokenType type;
    double value;
    char var[MAX_VAR_LENGTH];
} Token;

typedef struct {
    char var[MAX_VAR_LENGTH];
    double value;
} Variable;

Variable variables[MAX_VARS];
int varCount = 0;

char *input;
int pos = 0;
Token currentToken;

void error(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void skipWhitespace() {
    while (isspace(input[pos])) {
        pos++;
    }
}

Token getNextToken() {
    skipWhitespace();

    if (input[pos] == '\0') {
        return (Token){TOKEN_EOF, 0, ""};
    }

    if (isdigit(input[pos])) {
        double value = 0;
        while (isdigit(input[pos])) {
            value = value * 10 + (input[pos] - '0');
            pos++;
        }
        return (Token){TOKEN_NUM, value, ""};
    }

    if (isalpha(input[pos])) {
        char var[MAX_VAR_LENGTH];
        int i = 0;
        while (isalnum(input[pos]) && i < MAX_VAR_LENGTH - 1) {
            var[i++] = input[pos++];
        }
        var[i] = '\0';
        return (Token){TOKEN_VAR, 0, var};
    }

    switch (input[pos]) {
        case '+':
            pos++;
            return (Token){TOKEN_PLUS, 0, ""};
        case '-':
            pos++;
            return (Token){TOKEN_MINUS, 0, ""};
        case '*':
            pos++;
            return (Token){TOKEN_MUL, 0, ""};
        case '/':
            pos++;
            return (Token){TOKEN_DIV, 0, ""};
        case '=':
            pos++;
            return (Token){TOKEN_ASSIGN, 0, ""};
        case ';':
            pos++;
            return (Token){TOKEN_SEMI, 0, ""};
        default:
            return (Token){TOKEN_INVALID, 0, ""};
    }
}

int findVariable(const char *var) {
    for (int i = 0; i < varCount; i++) {
        if (strcmp(variables[i].var, var) == 0) {
            return i;
        }
    }
    return -1;
}

void assignVariable(const char *var, double value) {
    int index = findVariable(var);
    if (index == -1) {
        if (varCount < MAX_VARS) {
            strcpy(variables[varCount].var, var);
            variables[varCount].value = value;
            varCount++;
        } else {
            error("Maximum variable limit reached.");
        }
    } else {
        variables[index].value = value;
    }
}

double expression();

double factor() {
    Token token = currentToken;
    if (token.type == TOKEN_NUM) {
        currentToken = getNextToken();
        return token.value;
    } else if (token.type == TOKEN_VAR) {
        int index = findVariable(token.var);
        if (index == -1) {
            error("Undefined variable.");
        }
        currentToken = getNextToken();
        return variables[index].value;
    }
    error("Invalid factor.");
    return 0.0; // unreachable but avoids compiler warning
}

double term() {
    double result = factor();
    while (currentToken.type == TOKEN_MUL || currentToken.type == TOKEN_DIV) {
        Token token = currentToken;
        currentToken = getNextToken();
        if (token.type == TOKEN_MUL) {
            result *= factor();
        } else {
            result /= factor();
        }
    }
    return result;
}

double expression() {
    double result = term();
    while (currentToken.type == TOKEN_PLUS || currentToken.type == TOKEN_MINUS) {
        Token token = currentToken;
        currentToken = getNextToken();
        if (token.type == TOKEN_PLUS) {
            result += term();
        } else {
            result -= term();
        }
    }
    return result;
}

void parseAssignment() {
    if (currentToken.type != TOKEN_VAR) {
        error("Expected variable for assignment.");
    }
    char var[MAX_VAR_LENGTH];
    strcpy(var, currentToken.var);
    currentToken = getNextToken();

    if (currentToken.type != TOKEN_ASSIGN) {
        error("Expected '=' after variable.");
    }
    currentToken = getNextToken();
    
    double value = expression();
    assignVariable(var, value);
    
    if (currentToken.type != TOKEN_SEMI) {
        error("Expected ';' at the end of the statement.");
    }
    currentToken = getNextToken();
}

int main() {
    input = (char *)malloc(MAX_EXPR_LENGTH * sizeof(char));
    if (input == NULL) {
        error("Memory allocation failed.");
    }

    printf("Enter C-like expression (e.g., x = 3 + 4;), or type 'exit' to quit:\n");
    
    while (1) {
        printf("> ");
        if (!fgets(input, MAX_EXPR_LENGTH, stdin)) {
            break; // EOF
        }
        
        if (strncmp(input, "exit", 4) == 0) {
            break; // Exit condition
        }
        
        pos = 0;
        currentToken = getNextToken();
        
        while (currentToken.type != TOKEN_EOF) {
            parseAssignment();
        }
        
        // Reset position for the next statement
        pos = 0;
        currentToken = getNextToken();
    }

    free(input);
    return EXIT_SUCCESS;
}