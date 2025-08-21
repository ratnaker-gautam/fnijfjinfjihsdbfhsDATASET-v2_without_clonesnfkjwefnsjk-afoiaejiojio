//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKEN_LENGTH 256
#define MAX_JSON_SIZE 1024

typedef enum {
    TOKEN_NONE,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_BOOLEAN,
    TOKEN_NULL,
    TOKEN_OBJECT_START,
    TOKEN_OBJECT_END,
    TOKEN_ARRAY_START,
    TOKEN_ARRAY_END,
    TOKEN_COLON,
    TOKEN_COMMA
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LENGTH];
} Token;

typedef struct {
    size_t size;
    char *data;
} json_string;

void skip_whitespace(const char **input) {
    while (isspace(**input)) {
        (*input)++;
    }
}

Token next_token(const char **input) {
    skip_whitespace(input);

    Token token;
    token.type = TOKEN_NONE;
    token.value[0] = '\0';

    if (**input == '\0') {
        return token;
    }

    if (**input == '"') {
        (*input)++;
        char *ptr = token.value;
        while (**input != '"' && **input != '\0') {
            if (**input == '\\') {
                (*input)++;
                if (**input == 'n') {
                    *ptr++ = '\n';
                } else if (**input == 't') {
                    *ptr++ = '\t';
                } else {
                    *ptr++ = **input;
                }
            } else {
                *ptr++ = **input;
            }
            (*input)++;
        }
        *ptr = '\0';
        token.type = TOKEN_STRING;
        (*input)++;
    } else if (isdigit(**input) || **input == '-') {
        char *ptr = token.value;
        while (isdigit(**input) || **input == '-') {
            *ptr++ = **input;
            (*input)++;
        }
        *ptr = '\0';
        token.type = TOKEN_NUMBER;
    } else if (strncmp(*input, "true", 4) == 0) {
        strcpy(token.value, "true");
        token.type = TOKEN_BOOLEAN;
        (*input) += 4;
    } else if (strncmp(*input, "false", 5) == 0) {
        strcpy(token.value, "false");
        token.type = TOKEN_BOOLEAN;
        (*input) += 5;
    } else if (strncmp(*input, "null", 4) == 0) {
        strcpy(token.value, "null");
        token.type = TOKEN_NULL;
        (*input) += 4;
    } else if (**input == '{') {
        token.type = TOKEN_OBJECT_START;
        (*input)++;
    } else if (**input == '}') {
        token.type = TOKEN_OBJECT_END;
        (*input)++;
    } else if (**input == '[') {
        token.type = TOKEN_ARRAY_START;
        (*input)++;
    } else if (**input == ']') {
        token.type = TOKEN_ARRAY_END;
        (*input)++;
    } else if (**input == ':') {
        token.type = TOKEN_COLON;
        (*input)++;
    } else if (**input == ',') {
        token.type = TOKEN_COMMA;
        (*input)++;
    }

    return token;
}

void parse_value(const char **input);

void parse_object(const char **input) {
    printf("{\n");
    Token token;
    while ((token = next_token(input)).type != TOKEN_OBJECT_END) {
        if (token.type == TOKEN_STRING) {
            printf("  \"%s\": ", token.value);
            token = next_token(input);
            parse_value(input);
        }
    }
    printf("}\n");
}

void parse_array(const char **input) {
    printf("[\n");
    Token token;
    while ((token = next_token(input)).type != TOKEN_ARRAY_END) {
        parse_value(input);
        if (token.type == TOKEN_COMMA) {
            continue;
        }
    }
    printf("]\n");
}

void parse_value(const char **input) {
    Token token = next_token(input);
    switch (token.type) {
        case TOKEN_STRING:
            printf("  \"%s\"\n", token.value);
            break;
        case TOKEN_NUMBER:
            printf("  %s\n", token.value);
            break;
        case TOKEN_BOOLEAN:
            printf("  %s\n", token.value);
            break;
        case TOKEN_NULL:
            printf("  null\n");
            break;
        case TOKEN_OBJECT_START:
            parse_object(input);
            break;
        case TOKEN_ARRAY_START:
            parse_array(input);
            break;
        default:
            printf("  Unknown value\n");
            break;
    }
}

void parse_json(const char *input) {
    const char *ptr = input;
    while (*ptr) {
        Token token = next_token(&ptr);
        if (token.type == TOKEN_OBJECT_START) {
            parse_object(&ptr);
        } else if (token.type == TOKEN_ARRAY_START) {
            parse_array(&ptr);
        }
    }
}

int main() {
    char json[MAX_JSON_SIZE] = "{\"name\": \"John\", \"age\": 30, \"married\": false, \"children\": [\"Ann\", \"Billy\"], \"address\": {\"city\": \"New York\"}}";

    printf("Parsing JSON...\n");
    parse_json(json);
    return 0;
}