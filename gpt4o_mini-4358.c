//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 4096
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 256

typedef enum {
    JSON_OBJECT_START,
    JSON_OBJECT_END,
    JSON_STRING,
    JSON_COLON,
    JSON_COMMA,
    JSON_END
} TokenType;

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

void trim_whitespace(char **str) {
    while (isspace(**str)) (*str)++;
    char *end = *str + strlen(*str) - 1;
    while (end > *str && isspace(*end)) end--;
    *(end + 1) = '\0';
}

TokenType next_token(char **json, char *buffer) {
    trim_whitespace(json);
    if (**json == '{') {
        (*json)++;
        return JSON_OBJECT_START;
    }
    if (**json == '}') {
        (*json)++;
        return JSON_OBJECT_END;
    }
    if (**json == '\"') {
        (*json)++;
        char *start = *json;
        while (**json != '\"' && **json != '\0') {
            (*json)++;
        }
        size_t length = *json - start;
        strncpy(buffer, start, length);
        buffer[length] = '\0';
        (*json)++; // Move past ending quotation
        return JSON_STRING;
    }
    if (**json == ':') {
        (*json)++;
        return JSON_COLON;
    }
    if (**json == ',') {
        (*json)++;
        return JSON_COMMA;
    }
    if (**json == '\0') {
        return JSON_END;
    }
    return JSON_END; // Unknown token
}

int parse_json(const char *json_str) {
    char *json = (char *)json_str;
    TokenType token;
    KeyValuePair kvpairs[MAX_JSON_SIZE / 100]; // Roughly 100 key-value pairs
    int count = 0;

    while (1) {
        token = next_token(&json, kvpairs[count].key);

        if (token == JSON_OBJECT_START) {
            continue; // Ignore { starting bracket
        } 
        else if (token == JSON_OBJECT_END) {
            break; // End of object
        } 
        else if (token == JSON_STRING) {
            // Store the key
            strncpy(kvpairs[count].key, kvpairs[count].key, MAX_KEY_SIZE);
            token = next_token(&json, kvpairs[count].value);
            if (token == JSON_COLON) {
                token = next_token(&json, kvpairs[count].value); // Get value
                printf("Parsed key: %s, value: %s\n", kvpairs[count].key, kvpairs[count].value);
                count++;
            }
        }
        else if (token == JSON_END) {
            break; // End of JSON string
        }
    }
    return count;
}

int main() {
    const char *json_str = "{\"name\": \"John Doe\", \"age\": \"30\", \"city\": \"New York\"}";
    int count = parse_json(json_str);
    printf("Total key-value pairs parsed: %d\n", count);
    return 0;
}