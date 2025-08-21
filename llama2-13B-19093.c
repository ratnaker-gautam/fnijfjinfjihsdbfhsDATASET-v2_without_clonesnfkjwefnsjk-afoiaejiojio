//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_TOKEN_LEN 256
#define TOKEN_SEP " ,;()[]\n\t"

typedef enum {
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_LITERAL,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_PARENTHESIS,
    TOKEN_TYPE_BRACKET,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_NUMBER
} token_type_t;

struct token {
    token_type_t type;
    char *text;
    size_t len;
};

void parse_token(char *src, size_t len, struct token *token) {
    size_t i = 0;
    while (i < len && src[i] != '\0') {
        if (isspace(src[i])) {
            continue;
        }
        break;
    }
    token->text = src + i;
    token->len = len - i;
    if (token->len == 0) {
        token->type = TOKEN_TYPE_IDENTIFIER;
    } else {
        if (strchr(TOKEN_SEP, src[i])) {
            token->type = TOKEN_TYPE_OPERATOR;
        } else {
            token->type = TOKEN_TYPE_LITERAL;
        }
    }
}

int main(void) {
    char src[] = "int main() { return 42; }";
    size_t len = strlen(src);
    struct token token;
    parse_token(src, len, &token);
    printf("Token type: %d\n", token.type);
    printf("Token text: %s\n", token.text);
    printf("Token len: %zu\n", token.len);
    return 0;
}