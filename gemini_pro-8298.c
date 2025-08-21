//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 1024

enum json_token_type {
    JSON_TOKEN_INVALID,
    JSON_TOKEN_OBJECT_START,
    JSON_TOKEN_OBJECT_END,
    JSON_TOKEN_ARRAY_START,
    JSON_TOKEN_ARRAY_END,
    JSON_TOKEN_STRING,
    JSON_TOKEN_NUMBER,
    JSON_TOKEN_TRUE,
    JSON_TOKEN_FALSE,
    JSON_TOKEN_NULL
};

struct json_token {
    enum json_token_type type;
    char *value;
};

struct json_parser {
    char *input;
    int input_len;
    int input_pos;
    struct json_token token;
};

static void json_parser_init(struct json_parser *parser, char *input) {
    parser->input = input;
    parser->input_len = strlen(input);
    parser->input_pos = 0;
    parser->token.type = JSON_TOKEN_INVALID;
    parser->token.value = NULL;
}

static void json_parser_free(struct json_parser *parser) {
    if (parser->token.value != NULL) {
        free(parser->token.value);
    }
}

static int json_parser_next_token(struct json_parser *parser) {
    char *start = parser->input + parser->input_pos;
    char *end = start;

    while (end < parser->input + parser->input_len && *end != '\0') {
        switch (*end) {
            case ' ':
            case '\t':
            case '\r':
            case '\n':
                end++;
                break;
            case '{':
                parser->token.type = JSON_TOKEN_OBJECT_START;
                parser->token.value = NULL;
                parser->input_pos = end - parser->input + 1;
                return 1;
            case '}':
                parser->token.type = JSON_TOKEN_OBJECT_END;
                parser->token.value = NULL;
                parser->input_pos = end - parser->input + 1;
                return 1;
            case '[':
                parser->token.type = JSON_TOKEN_ARRAY_START;
                parser->token.value = NULL;
                parser->input_pos = end - parser->input + 1;
                return 1;
            case ']':
                parser->token.type = JSON_TOKEN_ARRAY_END;
                parser->token.value = NULL;
                parser->input_pos = end - parser->input + 1;
                return 1;
            case '"':
                end++;
                while (end < parser->input + parser->input_len && *end != '"') {
                    end++;
                }
                if (end < parser->input + parser->input_len) {
                    parser->token.type = JSON_TOKEN_STRING;
                    parser->token.value = malloc(end - start);
                    strncpy(parser->token.value, start + 1, end - start - 1);
                    parser->token.value[end - start - 1] = '\0';
                    parser->input_pos = end - parser->input + 1;
                    return 1;
                } else {
                    return -1;
                }
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
            case '-':
            case '.':
                while (end < parser->input + parser->input_len && isdigit(*end) || *end == '.' || *end == '-') {
                    end++;
                }
                parser->token.type = JSON_TOKEN_NUMBER;
                parser->token.value = malloc(end - start + 1);
                strncpy(parser->token.value, start, end - start);
                parser->token.value[end - start] = '\0';
                parser->input_pos = end - parser->input;
                return 1;
            case 't':
                if (strncmp(end, "true", 4) == 0) {
                    parser->token.type = JSON_TOKEN_TRUE;
                    parser->token.value = NULL;
                    parser->input_pos = end - parser->input + 4;
                    return 1;
                } else {
                    return -1;
                }
            case 'f':
                if (strncmp(end, "false", 5) == 0) {
                    parser->token.type = JSON_TOKEN_FALSE;
                    parser->token.value = NULL;
                    parser->input_pos = end - parser->input + 5;
                    return 1;
                } else {
                    return -1;
                }
            case 'n':
                if (strncmp(end, "null", 4) == 0) {
                    parser->token.type = JSON_TOKEN_NULL;
                    parser->token.value = NULL;
                    parser->input_pos = end - parser->input + 4;
                    return 1;
                } else {
                    return -1;
                }
            default:
                return -1;
        }
    }

    parser->token.type = JSON_TOKEN_INVALID;
    parser->token.value = NULL;
    return 0;
}

int main() {
    char *input = "{\"name\": \"John Doe\", \"age\": 30, \"occupation\": \"Software Engineer\"}";
    struct json_parser parser;

    json_parser_init(&parser, input);

    while (json_parser_next_token(&parser) > 0) {
        switch (parser.token.type) {
            case JSON_TOKEN_OBJECT_START:
                printf("Object start\n");
                break;
            case JSON_TOKEN_OBJECT_END:
                printf("Object end\n");
                break;
            case JSON_TOKEN_ARRAY_START:
                printf("Array start\n");
                break;
            case JSON_TOKEN_ARRAY_END:
                printf("Array end\n");
                break;
            case JSON_TOKEN_STRING:
                printf("String: %s\n", parser.token.value);
                break;
            case JSON_TOKEN_NUMBER:
                printf("Number: %s\n", parser.token.value);
                break;
            case JSON_TOKEN_TRUE:
                printf("True\n");
                break;
            case JSON_TOKEN_FALSE:
                printf("False\n");
                break;
            case JSON_TOKEN_NULL:
                printf("Null\n");
                break;
            case JSON_TOKEN_INVALID:
                printf("Invalid token\n");
                break;
        }
    }

    json_parser_free(&parser);

    return 0;
}