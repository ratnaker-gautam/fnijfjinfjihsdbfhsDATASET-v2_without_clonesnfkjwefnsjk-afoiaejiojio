//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define MAX_TOKENS 256

typedef enum {
    TOKEN_EOL,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_OPEN_PAREN,
    TOKEN_CLOSE_PAREN,
    TOKEN_SEMI,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_LENGTH];
} Token;

typedef struct {
    Token tokens[MAX_TOKENS];
    int current_token;
    int total_tokens;
} Lexer;

typedef struct {
    char *input;
    int position;
    int length;
} Parser;

void init_lexer(Lexer *lexer) {
    lexer->current_token = 0;
    lexer->total_tokens = 0;
}

void add_token(Lexer *lexer, TokenType type, const char *value) {
    if (lexer->total_tokens < MAX_TOKENS) {
        lexer->tokens[lexer->total_tokens].type = type;
        strncpy(lexer->tokens[lexer->total_tokens].value, value, MAX_LENGTH);
        lexer->total_tokens++;
    }
}

void lex(Lexer *lexer, const char *input) {
    char current_token[MAX_LENGTH];
    int length = 0;
    int i = 0;
    
    while (input[i] != '\0') {
        if (isspace(input[i])) {
            if (length > 0) {
                current_token[length] = '\0';
                add_token(lexer, TOKEN_IDENTIFIER, current_token);
                length = 0;
            }
            i++;
            continue;
        }

        if (isalpha(input[i])) {
            while (isalnum(input[i])) {
                current_token[length++] = input[i++];
            }
            current_token[length] = '\0';
            add_token(lexer, TOKEN_IDENTIFIER, current_token);
            length = 0;
            continue;
        }

        if (isdigit(input[i])) {
            while (isdigit(input[i])) {
                current_token[length++] = input[i++];
            }
            current_token[length] = '\0';
            add_token(lexer, TOKEN_NUMBER, current_token);
            length = 0;
            continue;
        }

        switch (input[i]) {
            case '+':
            case '-':
            case '*':
            case '/':
                current_token[0] = input[i++];
                current_token[1] = '\0';
                add_token(lexer, TOKEN_OPERATOR, current_token);
                break;
            case '(':
                current_token[0] = input[i++];
                current_token[1] = '\0';
                add_token(lexer, TOKEN_OPEN_PAREN, current_token);
                break;
            case ')':
                current_token[0] = input[i++];
                current_token[1] = '\0';
                add_token(lexer, TOKEN_CLOSE_PAREN, current_token);
                break;
            case ';':
                current_token[0] = input[i++];
                current_token[1] = '\0';
                add_token(lexer, TOKEN_SEMI, current_token);
                break;
            default:
                current_token[0] = input[i++];
                current_token[1] = '\0';
                add_token(lexer, TOKEN_UNKNOWN, current_token);
                break;
        }
    }

    add_token(lexer, TOKEN_EOL, "");
}

void init_parser(Parser *parser, const char *input) {
    parser->input = (char *)input;
    parser->position = 0;
    parser->length = strlen(input);
}

Token *next_token(Lexer *lexer) {
    if (lexer->current_token < lexer->total_tokens) {
        return &lexer->tokens[lexer->current_token++];
    } else {
        Token *eof_token = (Token *)malloc(sizeof(Token));
        eof_token->type = TOKEN_EOL;
        strcpy(eof_token->value, "");
        return eof_token;
    }
}

void process_tokens(Lexer *lexer) {
    Token *token;
    while ((token = next_token(lexer))->type != TOKEN_EOL) {
        printf("Token: Type = %d, Value = '%s'\n", token->type, token->value);
        free(token);
    }
    free(token);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_string>\n", argv[0]);
        return 1;
    }

    Lexer lexer;
    Parser parser;

    init_lexer(&lexer);
    lex(&lexer, argv[1]);
    process_tokens(&lexer);

    return 0;
}