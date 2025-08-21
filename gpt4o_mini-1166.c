//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_PUNCTUATION,
    TOKEN_KEYWORD,
    TOKEN_UNKNOWN,
    TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

const char *keywords[] = {
    "int", "float", "char", "if", "else", "for", "while", "return", "void", NULL
};

int is_keyword(const char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

Token get_next_token(const char **input) {
    while (isspace(**input)) (*input)++; // Skip whitespace

    if (**input == '\0') {
        return (Token){TOKEN_EOF, ""}; // End of file
    }

    char buffer[MAX_TOKEN_LENGTH];
    int buf_index = 0;

    // Identifiers and keywords
    if (isalpha(**input) || **input == '_') {
        while (isalnum(**input) || **input == '_') {
            buffer[buf_index++] = **input;
            (*input)++;
            if (buf_index >= MAX_TOKEN_LENGTH - 1) break;
        }
        buffer[buf_index] = '\0';
        TokenType type = is_keyword(buffer) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
        return (Token){type, ""};
    }

    // Numbers
    if (isdigit(**input)) {
        while (isdigit(**input)) {
            buffer[buf_index++] = **input;
            (*input)++;
            if (buf_index >= MAX_TOKEN_LENGTH - 1) break;
        }
        buffer[buf_index] = '\0';
        return (Token){TOKEN_NUMBER, ""};
    }

    // Operators
    if (strchr("+-*/=", **input)) {
        buffer[0] = **input;
        buffer[1] = '\0';
        (*input)++;
        return (Token){TOKEN_OPERATOR, ""};
    }

    // Punctuation
    if (strchr("();,{}", **input)) {
        buffer[0] = **input;
        buffer[1] = '\0';
        (*input)++;
        return (Token){TOKEN_PUNCTUATION, ""};
    }

    // Unknown token
    buffer[0] = **input;
    buffer[1] = '\0';
    (*input)++;
    return (Token){TOKEN_UNKNOWN, ""};
}

void print_token(Token token) {
    const char *type_names[] = {
        "IDENTIFIER", "NUMBER", "OPERATOR", "PUNCTUATION", "KEYWORD", "UNKNOWN", "EOF"
    };
    printf("Token type: %s, value: '%s'\n", type_names[token.type], token.value);
}

void tokenize(const char *input) {
    const char *p = input;
    Token token;

    do {
        token = get_next_token(&p);
        print_token(token);
    } while (token.type != TOKEN_EOF);
}

int main() {
    const char *test_code = "int main() {\n"
                            "    int a = 5;\n"
                            "    float b = 3.14;\n"
                            "    if (a > b) {\n"
                            "        return a;\n"
                            "    } else {\n"
                            "        return b;\n"
                            "    }\n"
                            "}\n";
    
    printf("Tokenizing the following code:\n%s\n", test_code);
    tokenize(test_code);

    return 0;
}