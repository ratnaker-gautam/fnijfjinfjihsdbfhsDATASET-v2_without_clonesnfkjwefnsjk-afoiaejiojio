//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define INDENT_SIZE 4

typedef enum {
    NONE,
    OPEN_TAG,
    CLOSE_TAG,
    SELF_CLOSE_TAG,
    TEXT
} TokenType;

typedef struct {
    TokenType type;
    char *value;
} Token;

void print_indent(int level) {
    for (int i = 0; i < level * INDENT_SIZE; i++) {
        putchar(' ');
    }
}

Token *create_token(TokenType type, const char *value) {
    Token *token = (Token *)malloc(sizeof(Token));
    token->type = type;
    token->value = strdup(value);
    return token;
}

void free_token(Token *token) {
    free(token->value);
    free(token);
}

TokenType get_token_type(const char *token) {
    if (token[0] == '<') {
        if (token[strlen(token) - 1] == '/') {
            return SELF_CLOSE_TAG;
        } else if (token[1] == '/') {
            return CLOSE_TAG;
        } else {
            return OPEN_TAG;
        }
    }
    return TEXT;
}

void beautify_html(const char *input) {
    FILE *fp = fopen(input, "r");
    if (!fp) {
        perror("Unable to open file");
        return;
    }

    char buffer[BUFFER_SIZE];
    int indent_level = 0;
    int is_closing_tag = 0;

    while (fgets(buffer, BUFFER_SIZE, fp)) {
        char *token = strtok(buffer, " \n");
        
        while (token != NULL) {
            TokenType type = get_token_type(token);

            if (type == OPEN_TAG) {
                print_indent(indent_level);
                printf("%s\n", token);
                indent_level++;
            } else if (type == CLOSE_TAG) {
                indent_level--;
                print_indent(indent_level);
                printf("%s\n", token);
                is_closing_tag = 1;
            } else if (type == SELF_CLOSE_TAG) {
                print_indent(indent_level);
                printf("%s\n", token);
            } else { // TEXT
                if (!is_closing_tag) {
                    print_indent(indent_level);
                    printf("%s ", token);
                }
            }
            token = strtok(NULL, " \n");
            is_closing_tag = 0;
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <html_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    beautify_html(argv[1]);

    return EXIT_SUCCESS;
}