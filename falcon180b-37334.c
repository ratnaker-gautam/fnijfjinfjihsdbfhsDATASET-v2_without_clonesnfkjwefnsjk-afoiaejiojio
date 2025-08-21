//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_LINE_SIZE 1000

typedef struct {
    char *keywords[MAX_TOKENS];
    int num_keywords;
    int (*parse_fn)(char *token);
} parser_t;

int add_keyword(parser_t *parser, char *keyword) {
    if (parser->num_keywords >= MAX_TOKENS) {
        return -1;
    }
    parser->keywords[parser->num_keywords++] = strdup(keyword);
    return 0;
}

int parse_int(char *token) {
    return atoi(token);
}

int parse_float(char *token) {
    return atof(token);
}

int parse_string(char *token) {
    return 0;
}

void print_tokens(char **tokens, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s ", tokens[i]);
    }
    printf("\n");
}

int main() {
    parser_t parser;
    memset(&parser, 0, sizeof(parser_t));
    add_keyword(&parser, "int");
    add_keyword(&parser, "float");
    add_keyword(&parser, "string");

    char line[MAX_LINE_SIZE];
    while (fgets(line, sizeof(line), stdin)) {
        char *tokens[MAX_TOKENS];
        int num_tokens = tokenize(line, tokens);

        for (int i = 0; i < num_tokens; i++) {
            if (parser.keywords[i]) {
                printf("Keyword found: %s\n", parser.keywords[i]);
            }
        }
    }

    return 0;
}

int tokenize(char *line, char **tokens) {
    int num_tokens = 0;
    char *token = strtok(line, " ");
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
    return num_tokens;
}