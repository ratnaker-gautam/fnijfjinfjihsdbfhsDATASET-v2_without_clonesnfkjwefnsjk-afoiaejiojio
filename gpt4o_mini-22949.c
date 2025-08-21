//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024

typedef struct {
    char key[MAX_BUFFER];
    char value[MAX_BUFFER];
} KeyValue;

typedef struct {
    KeyValue *pairs;
    size_t size;
    size_t capacity;
} JSONObject;

void init_json_object(JSONObject *obj) {
    obj->size = 0;
    obj->capacity = 10; // Initial capacity
    obj->pairs = malloc(obj->capacity * sizeof(KeyValue));
}

void free_json_object(JSONObject *obj) {
    free(obj->pairs);
    obj->pairs = NULL;
    obj->size = 0;
    obj->capacity = 0;
}

void expand_capacity(JSONObject *obj) {
    obj->capacity *= 2;
    obj->pairs = realloc(obj->pairs, obj->capacity * sizeof(KeyValue));
}

void add_key_value(JSONObject *obj, const char *key, const char *value) {
    if (obj->size >= obj->capacity) {
        expand_capacity(obj);
    }
    strncpy(obj->pairs[obj->size].key, key, MAX_BUFFER);
    strncpy(obj->pairs[obj->size].value, value, MAX_BUFFER);
    obj->size++;
}

void trim_whitespace(char **str) {
    char *end;

    while (isspace((unsigned char)**str)) (*str)++;
    end = *str + strlen(*str) - 1;
    while (end > *str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
}

char *read_string(const char **json) {
    const char *start = *json + 1; // Skip initial quote
    while (**json && **json != '"') (*json)++;
    size_t length = *json - start;
    
    char *result = malloc(length + 1);
    strncpy(result, start, length);
    result[length] = '\0';

    (*json)++; // Skip closing quote
    return result;
}

void parse_json(const char *json, JSONObject *obj) {
    while (*json) {
        // Skip whitespace
        while (isspace((unsigned char)*json)) json++;

        // Check for a key
        if (*json == '"') {
            char *key = read_string(&json);
            trim_whitespace((char **)&json); // trim whitespace after key
            
            if (*json == ':') json++; // Skip ':'
            trim_whitespace((char **)&json); // trim whitespace after ':'
            
            // Read value
            char *value = NULL;
            if (*json == '"') {
                value = read_string(&json);
            } else if (isdigit(*json) || *json == '-') {
                char *end;
                long num = strtol(json, &end, 10);
                value = malloc(20);
                snprintf(value, 20, "%ld", num);
                json = end;
            }

            if (key && value) {
                add_key_value(obj, key, value);
                free(key);
                free(value);
            }
        }

        if (*json == ',') json++; // Skip to the next key-value pair
    }
}

void print_json_object(JSONObject *obj) {
    printf("{\n");
    for (size_t i = 0; i < obj->size; i++) {
        printf("  \"%s\": \"%s\"", obj->pairs[i].key, obj->pairs[i].value);
        if (i < obj->size - 1) printf(",");
        printf("\n");
    }
    printf("}\n");
}

int main() {
    const char *json_string = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    JSONObject json_object;

    init_json_object(&json_object);
    parse_json(json_string, &json_object);
    print_json_object(&json_object);
    free_json_object(&json_object);

    return 0;
}