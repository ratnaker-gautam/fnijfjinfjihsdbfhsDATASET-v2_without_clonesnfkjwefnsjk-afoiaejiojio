//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256
#define MAX_DEPTH 10

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

typedef struct {
    KeyValue kv[MAX_DEPTH];
    int size;
} JsonObject;

void init_json_object(JsonObject *obj) {
    obj->size = 0;
}

int is_whitespace(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

void skip_whitespace(const char **ptr) {
    while (is_whitespace(**ptr)) {
        (*ptr)++;
    }
}

void parse_string(const char **ptr, char *buffer) {
    (*ptr)++; // Skip the starting quote
    char *start = buffer;

    while (**ptr != '"' && **ptr != '\0') {
        if (**ptr == '\\') {
            (*ptr)++; // Skip the escape character
        }
        *start++ = **ptr;
        (*ptr)++;
    }
    *start = '\0';
    (*ptr)++; // Skip the ending quote
}

void parse_value(const char **ptr, char *value) {
    skip_whitespace(ptr);

    if (**ptr == '"') {
        parse_string(ptr, value);
    } else {
        char *start = value;
        while (!is_whitespace(**ptr) && **ptr != ',' && **ptr != '}') {
            *start++ = **ptr;
            (*ptr)++;
        }
        *start = '\0';
    }
}

void parse_key_value(const char **ptr, JsonObject *obj) {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];

    // Parse key
    if (**ptr != '"') {
        fprintf(stderr, "Error: Expected a string key.\n");
        exit(EXIT_FAILURE);
    }
    parse_string(ptr, key);

    skip_whitespace(ptr);
    if (**ptr != ':') {
        fprintf(stderr, "Error: Expected ':' after key.\n");
        exit(EXIT_FAILURE);
    }
    (*ptr)++; // Skip the colon

    // Parse value
    parse_value(ptr, value);

    strncpy(obj->kv[obj->size].key, key, MAX_KEY_SIZE);
    strncpy(obj->kv[obj->size].value, value, MAX_VALUE_SIZE);
    obj->size++;
}

void parse_json(const char *json, JsonObject *obj) {
    const char *ptr = json;

    while (*ptr != '\0') {
        skip_whitespace(&ptr);
        if (*ptr == '{') {
            ptr++; // Skip the opening brace
            while (*ptr != '}' && *ptr != '\0') {
                parse_key_value(&ptr, obj);
                skip_whitespace(&ptr);
                if (*ptr == ',') {
                    ptr++; // Skip the comma
                }
            }
            if (*ptr == '}') {
                ptr++; // Skip the closing brace
            }
        } else {
            fprintf(stderr, "Error: Expected '{' at the start of JSON. Found '%c'.\n", *ptr);
            exit(EXIT_FAILURE);
        }
    }
}

void print_json_object(const JsonObject *obj) {
    printf("{\n");
    for (int i = 0; i < obj->size; i++) {
        printf("  \"%s\": \"%s\"", obj->kv[i].key, obj->kv[i].value);
        if (i < obj->size - 1) {
            printf(",");
        }
        printf("\n");
    }
    printf("}\n");
}

int main() {
    char json[MAX_JSON_SIZE];
    JsonObject jsonObject;

    printf("Enter JSON string (max length %d):\n", MAX_JSON_SIZE);
    if (!fgets(json, sizeof(json), stdin)) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(json);
    if (len > 0 && json[len - 1] == '\n') {
        json[len - 1] = '\0';
    }

    init_json_object(&jsonObject);
    parse_json(json, &jsonObject);
    print_json_object(&jsonObject);

    return EXIT_SUCCESS;
}