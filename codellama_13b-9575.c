//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_DEPTH 10
#define MAX_JSON_TOKEN_SIZE 100

typedef struct {
    char type;
    char value[MAX_JSON_TOKEN_SIZE];
} json_token_t;

void parse_json(char *json_str, json_token_t *tokens, int *num_tokens) {
    char *start, *end, *p;
    int depth = 0;
    int i = 0;

    start = json_str;
    end = json_str;
    p = start;

    while (p < end) {
        if (*p == '{') {
            depth++;
        } else if (*p == '}') {
            depth--;
        } else if (*p == '"') {
            // skip quotes
            p++;
            while (*p != '"') {
                p++;
            }
            p++;
        } else if (*p == ',' || *p == ':') {
            // skip comma or colon
            p++;
        } else {
            // found a token
            tokens[i].type = *p;
            memcpy(tokens[i].value, p, sizeof(char) * (end - p));
            i++;
        }
        p++;
    }
    *num_tokens = i;
}

int main() {
    char json_str[] = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    json_token_t tokens[MAX_JSON_DEPTH];
    int num_tokens;

    parse_json(json_str, tokens, &num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: type=%c value=%s\n", i, tokens[i].type, tokens[i].value);
    }

    return 0;
}