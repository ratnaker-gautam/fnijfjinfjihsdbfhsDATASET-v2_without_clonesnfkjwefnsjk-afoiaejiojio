//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

typedef struct {
    char *input;
    int input_size;
    int current_pos;
} Input;

typedef struct {
    Input *input;
    char *current_token;
    char *current_value;
} Parser;

void init_input(Input *input, char *input_str) {
    input->input = input_str;
    input->input_size = strlen(input_str);
    input->current_pos = 0;
}

void init_parser(Parser *parser, Input *input) {
    parser->input = input;
    parser->current_token = NULL;
    parser->current_value = NULL;
}

char *get_next_token(Parser *parser) {
    if (parser->current_token != NULL) {
        free(parser->current_token);
    }

    while (parser->input->current_pos < parser->input->input_size &&
           parser->input->input[parser->input->current_pos] == ' ') {
        parser->input->current_pos++;
    }

    if (parser->input->current_pos >= parser->input->input_size) {
        parser->current_token = NULL;
        return NULL;
    }

    int token_start = parser->input->current_pos;
    while (parser->input->current_pos < parser->input->input_size &&
           parser->input->input[parser->input->current_pos] != ' ') {
        parser->input->current_pos++;
    }

    parser->current_token = malloc(parser->input->current_pos - token_start + 1);
    memcpy(parser->current_token, &parser->input->input[token_start], parser->input->current_pos - token_start);
    parser->current_token[parser->input->current_pos - token_start] = '\0';

    return parser->current_token;
}

char *get_next_value(Parser *parser) {
    if (parser->current_value != NULL) {
        free(parser->current_value);
    }

    while (parser->input->current_pos < parser->input->input_size &&
           parser->input->input[parser->input->current_pos] == ' ') {
        parser->input->current_pos++;
    }

    if (parser->input->current_pos >= parser->input->input_size) {
        parser->current_value = NULL;
        return NULL;
    }

    int value_start = parser->input->current_pos;
    while (parser->input->current_pos < parser->input->input_size &&
           parser->input->input[parser->input->current_pos] != '\n') {
        parser->input->current_pos++;
    }

    parser->current_value = malloc(parser->input->current_pos - value_start + 1);
    memcpy(parser->current_value, &parser->input->input[value_start], parser->input->current_pos - value_start);
    parser->current_value[parser->input->current_pos - value_start] = '\0';

    return parser->current_value;
}

int main() {
    char *input_str = "PRINT \"Hello, world!\"";
    Input input;
    init_input(&input, input_str);

    Parser parser;
    init_parser(&parser, &input);

    char *token;
    char *value;

    while ((token = get_next_token(&parser)) != NULL) {
        if (strcmp(token, "PRINT") == 0) {
            value = get_next_value(&parser);
            printf("%s", value);
        }
    }

    return 0;
}