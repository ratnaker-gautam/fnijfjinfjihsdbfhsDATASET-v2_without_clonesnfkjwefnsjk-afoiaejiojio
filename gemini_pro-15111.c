//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
#define T_TAG_START 1
#define T_TAG_END 2
#define T_TEXT 3
#define T_COMMENT 4
#define T_DOCTYPE 5
#define T_EOF 6

// Token struct
typedef struct token {
    int type;
    char *content;
} token;

// Tokenizer struct
typedef struct tokenizer {
    char *input;
    int pos;
    int len;
    token *current_token;
} tokenizer;

// Tokenizer functions
void tokenizer_init(tokenizer *t, char *input) {
    t->input = input;
    t->pos = 0;
    t->len = strlen(input);
    t->current_token = NULL;
}

token *tokenizer_next(tokenizer *t) {
    if (t->pos >= t->len) {
        t->current_token = NULL;
        return NULL;
    }

    // Skip whitespace
    while (t->pos < t->len && t->input[t->pos] == ' ') {
        t->pos++;
    }

    // Check for end of file
    if (t->pos >= t->len) {
        t->current_token = NULL;
        return NULL;
    }

    // Check for tag start
    if (t->input[t->pos] == '<') {
        t->pos++;
        if (t->input[t->pos] == '/') {
            t->pos++;
            t->current_token = malloc(sizeof(token));
            t->current_token->type = T_TAG_END;
            t->current_token->content = malloc(strlen(t->input + t->pos) + 1);
            strcpy(t->current_token->content, t->input + t->pos);
            t->pos += strlen(t->current_token->content);
        } else {
            t->current_token = malloc(sizeof(token));
            t->current_token->type = T_TAG_START;
            t->current_token->content = malloc(strlen(t->input + t->pos) + 1);
            strcpy(t->current_token->content, t->input + t->pos);
            t->pos += strlen(t->current_token->content);
        }
        return t->current_token;
    }

    // Check for comment
    if (t->input[t->pos] == '-' && t->input[t->pos + 1] == '-') {
        t->pos += 2;
        t->current_token = malloc(sizeof(token));
        t->current_token->type = T_COMMENT;
        t->current_token->content = malloc(strlen(t->input + t->pos) + 1);
        strcpy(t->current_token->content, t->input + t->pos);
        t->pos += strlen(t->current_token->content);
        return t->current_token;
    }

    // Check for doctype
    if (t->input[t->pos] == '!' && t->input[t->pos + 1] == 'D' && t->input[t->pos + 2] == 'O' && t->input[t->pos + 3] == 'C' && t->input[t->pos + 4] == 'T' && t->input[t->pos + 5] == 'Y' && t->input[t->pos + 6] == 'P' && t->input[t->pos + 7] == 'E') {
        t->pos += 8;
        t->current_token = malloc(sizeof(token));
        t->current_token->type = T_DOCTYPE;
        t->current_token->content = malloc(strlen(t->input + t->pos) + 1);
        strcpy(t->current_token->content, t->input + t->pos);
        t->pos += strlen(t->current_token->content);
        return t->current_token;
    }

    // Text
    t->current_token = malloc(sizeof(token));
    t->current_token->type = T_TEXT;
    t->current_token->content = malloc(strlen(t->input + t->pos) + 1);
    strcpy(t->current_token->content, t->input + t->pos);
    t->pos += strlen(t->current_token->content);
    return t->current_token;
}

// Beautifier functions
void beautify(char *input) {
    tokenizer t;
    tokenizer_init(&t, input);
    token *token;
    int indent = 0;
    while ((token = tokenizer_next(&t)) != NULL) {
        switch (token->type) {
            case T_TAG_START:
                printf("%*s<%s>", indent, "", token->content);
                indent++;
                break;
            case T_TAG_END:
                indent--;
                printf("%*s</%s>", indent, "", token->content);
                break;
            case T_TEXT:
                printf("%s", token->content);
                break;
            case T_COMMENT:
                printf("<!--%s-->", token->content);
                break;
            case T_DOCTYPE:
                printf("<!DOCTYPE %s>", token->content);
                break;
            case T_EOF:
                break;
        }
        free(token->content);
        free(token);
    }
}

// Main function
int main() {
    char *input = "<!DOCTYPE html><html><head><title>Beautifier</title></head><body><h1>Hello, world!</h1></body></html>";
    beautify(input);
    return 0;
}