//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_SIZE 256
#define MAX_JSON_SIZE 1024

typedef struct KeyValue {
    char key[MAX_TOKEN_SIZE];
    char value[MAX_TOKEN_SIZE];
} KeyValue;

typedef struct JSONParser {
    KeyValue pairs[MAX_JSON_SIZE];
    int count;
} JSONParser;

void init_parser(JSONParser *parser) {
    parser->count = 0;
}

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
}

void parse_key_value(const char *json, JSONParser *parser) {
    char *key_start = strchr(json, '"') + 1;
    char *key_end = strchr(key_start, '"');
    if (!key_end) return;

    char key[MAX_TOKEN_SIZE];
    strncpy(key, key_start, key_end - key_start);
    key[key_end - key_start] = '\0';

    char *colon_pos = strchr(key_end, ':') + 1;
    char *value_start = colon_pos;
    char *value_end = strchr(value_start, ',');

    // Handle the end of the JSON string
    if (!value_end) {
        value_end = strchr(value_start, '}');
    }

    char value[MAX_TOKEN_SIZE];
    strncpy(value, value_start, value_end - value_start);
    value[value_end - value_start] = '\0';
    trim_whitespace(value);

    strcpy(parser->pairs[parser->count].key, key);
    strcpy(parser->pairs[parser->count++].value, value);
}

void parse_json(const char *json, JSONParser *parser) {
    const char *current = json;

    while (*current) {
        if (*current == '{') {
            current++;
            continue;
        } else if (*current == '}') {
            break;
        } else if (*current == '"') {
            parse_key_value(current, parser);
            current += (strchr(current, '}') - current) + 1;
        } else {
            current++;
        }
    }
}

void print_parsed_json(const JSONParser *parser) {
    for (int i = 0; i < parser->count; i++) {
        printf("Key: %s, Value: %s\n", parser->pairs[i].key, parser->pairs[i].value);
    }
}

int main() {
    const char *json_string = "{\"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\"}";
    
    JSONParser parser;
    init_parser(&parser);
    parse_json(json_string, &parser);
    print_parsed_json(&parser);
    
    return 0;
}