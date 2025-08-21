//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512
#define MAX_TOKEN_LENGTH 64
#define MAX_TOKENS 128

enum TokenType {
    TOKEN_UNKNOWN,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_SEMICOLON,
    TOKEN_OPEN_PAREN,
    TOKEN_CLOSE_PAREN,
    TOKEN_OPEN_BRACE,
    TOKEN_CLOSE_BRACE
};

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    enum TokenType type;
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int tokenCount;
} TokenList;

const char *keywords[] = {
    "int", "float", "double", "if", "else", "while", 
    "return", "void", "for", "include", "define", 
    "break", "continue", "switch", "case", NULL
};

int isKeyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isOperator(char ch) {
    return strchr("+-*/%=&|<>!", ch) != NULL;
}

int isDelimiter(char ch) {
    return isspace(ch) || ch == ';' || ch == '(' || ch == ')'
           || ch == '{' || ch == '}';
}

void tokenizeLine(const char *line, TokenList *tokenList) {
    char currentToken[MAX_TOKEN_LENGTH] = {0};
    int currentIndex = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        char ch = line[i];

        if (isDelimiter(ch)) {
            if (currentIndex > 0) {
                currentToken[currentIndex] = '\0';
                Token token;
                strcpy(token.value, currentToken);
                if (isKeyword(token.value)) {
                    token.type = TOKEN_KEYWORD;
                } else if (isdigit(token.value[0])) {
                    token.type = TOKEN_NUMBER;
                } else {
                    token.type = TOKEN_IDENTIFIER;
                }
                tokenList->tokens[tokenList->tokenCount++] = token;
                currentIndex = 0;
            }

            if (ch == ';') {
                Token token = { .value = ";", .type = TOKEN_SEMICOLON };
                tokenList->tokens[tokenList->tokenCount++] = token;
            } else if (ch == '(') {
                Token token = { .value = "(", .type = TOKEN_OPEN_PAREN };
                tokenList->tokens[tokenList->tokenCount++] = token;
            } else if (ch == ')') {
                Token token = { .value = ")", .type = TOKEN_CLOSE_PAREN };
                tokenList->tokens[tokenList->tokenCount++] = token;
            } else if (ch == '{') {
                Token token = { .value = "{", .type = TOKEN_OPEN_BRACE };
                tokenList->tokens[tokenList->tokenCount++] = token;
            } else if (ch == '}') {
                Token token = { .value = "}", .type = TOKEN_CLOSE_BRACE };
                tokenList->tokens[tokenList->tokenCount++] = token;
            }
        } else if (isOperator(ch)) {
            if (currentIndex > 0) {
                currentToken[currentIndex] = '\0';
                Token token;
                strcpy(token.value, currentToken);
                token.type = isKeyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;  
                tokenList->tokens[tokenList->tokenCount++] = token;
                currentIndex = 0;
            }
            Token token = { .value = {ch}, .type = TOKEN_OPERATOR };
            tokenList->tokens[tokenList->tokenCount++] = token;
        } else {
            currentToken[currentIndex++] = ch;
        }
    }

    if (currentIndex > 0) {
        currentToken[currentIndex] = '\0';
        Token token;
        strcpy(token.value, currentToken);
        token.type = isKeyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
        tokenList->tokens[tokenList->tokenCount++] = token;
    }
}

void printTokenList(const TokenList *tokenList) {
    for (int i = 0; i < tokenList->tokenCount; i++) {
        printf("Token: %-15s Type: ", tokenList->tokens[i].value);
        switch (tokenList->tokens[i].type) {
            case TOKEN_KEYWORD: printf("Keyword\n"); break;
            case TOKEN_IDENTIFIER: printf("Identifier\n"); break;
            case TOKEN_NUMBER: printf("Number\n"); break;
            case TOKEN_OPERATOR: printf("Operator\n"); break;
            case TOKEN_SEMICOLON: printf("Semicolon\n"); break;
            case TOKEN_OPEN_PAREN: printf("Open Parenthesis\n"); break;
            case TOKEN_CLOSE_PAREN: printf("Close Parenthesis\n"); break;
            case TOKEN_OPEN_BRACE: printf("Open Brace\n"); break;
            case TOKEN_CLOSE_BRACE: printf("Close Brace\n"); break;
            default: printf("Unknown\n"); break;
        }
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    TokenList tokenList = {0};

    printf("Enter C code lines (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);
        
        if (strncmp(line, "exit", 4) == 0) {
            break;
        }

        tokenizeLine(line, &tokenList);
        printTokenList(&tokenList);
        
        tokenList.tokenCount = 0; // Reset token list for the next line
    }

    return 0;
}