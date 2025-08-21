//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LENGTH 100
#define MAX_LINE_LENGTH 256
#define MAX_SYMBOLS 50

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_DELIMITER,
    TOKEN_KEYWORD,
    TOKEN_EOF,
    TOKEN_INVALID
} TokenType;

typedef struct {
    char value[MAX_TOKEN_LENGTH];
    TokenType type;
} Token;

const char *keywords[] = {
    "int", "float", "double", "char", "if", "else", "for", "while",
    "return", "void", "break", "continue", "switch", "case", "default",
    "include", NULL
};

const char operators[] = "+-*/%=";
const char delimiters[] = "();,{}";

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char c) {
    return strchr(operators, c) != NULL;
}

int is_delimiter(char c) {
    return strchr(delimiters, c) != NULL;
}

int is_numeric(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

Token get_next_token(FILE *source) {
    Token token;
    int ch, index = 0;
    token.type = TOKEN_INVALID;

    while ((ch = fgetc(source)) != EOF) {
        if (isspace(ch)) {
            continue;
        }
        
        if (isalpha(ch)) {
            do {
                token.value[index++] = ch;
                ch = fgetc(source);
            } while (isalnum(ch));

            ungetc(ch, source); // Push back the unread character
            token.value[index] = '\0';
            token.type = is_keyword(token.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
            return token;
        }

        if (isdigit(ch)) {
            do {
                token.value[index++] = ch;
                ch = fgetc(source);
            } while (isdigit(ch));

            ungetc(ch, source); // Push back the unread character
            token.value[index] = '\0';
            token.type = TOKEN_NUMBER;
            return token;
        }

        if (is_operator(ch)) {
            token.value[0] = ch;
            token.value[1] = '\0';
            token.type = TOKEN_OPERATOR;
            return token;
        }

        if (is_delimiter(ch)) {
            token.value[0] = ch;
            token.value[1] = '\0';
            token.type = TOKEN_DELIMITER;
            return token;
        }
        
        token.value[0] = ch;
        token.value[1] = '\0';
        token.type = TOKEN_INVALID;
        return token;
    }

    token.type = TOKEN_EOF;
    token.value[0] = '\0';
    return token;
}

void print_token(Token token) {
    char *type_name;
    switch (token.type) {
        case TOKEN_IDENTIFIER:   type_name = "IDENTIFIER"; break;
        case TOKEN_NUMBER:       type_name = "NUMBER"; break;
        case TOKEN_OPERATOR:     type_name = "OPERATOR"; break;
        case TOKEN_DELIMITER:    type_name = "DELIMITER"; break;
        case TOKEN_KEYWORD:      type_name = "KEYWORD"; break;
        case TOKEN_EOF:          type_name = "EOF"; break;
        default:                 type_name = "INVALID"; break;
    }
    printf("Token: %-12s Type: %-12s\n", token.value, type_name);
}

void parse_file(const char *filename) {
    FILE *source = fopen(filename, "r");
    if (!source) {
        perror("Failed to open file");
        return;
    }

    Token token;
    do {
        token = get_next_token(source);
        print_token(token);
    } while (token.type != TOKEN_EOF);

    fclose(source);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_file(argv[1]);
    return EXIT_SUCCESS;
}