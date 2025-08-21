//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 128
#define MAX_VALUE_LENGTH 256
#define MAX_JSON_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JsonElement;

typedef struct {
    JsonElement elements[MAX_JSON_LENGTH / (MAX_KEY_LENGTH + MAX_VALUE_LENGTH)];
    size_t size;
} JsonObject;

void trim_whitespace(char *str) {
    char *end;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
}

void parse_element(char *json, JsonElement *element) {
    char *key_start = strchr(json, '"') + 1;
    char *key_end = strchr(key_start, '"');
    size_t key_length = key_end - key_start;
    strncpy(element->key, key_start, key_length);
    element->key[key_length] = '\0';

    char *value_start = strchr(key_end + 1, ':') + 1;
    trim_whitespace(value_start);

    if (*value_start == '"') {
        char *value_end = strchr(value_start + 1, '"');
        size_t value_length = value_end - value_start - 1;
        strncpy(element->value, value_start + 1, value_length);
        element->value[value_length] = '\0';
    } else {
        char *value_end = strpbrk(value_start, ",}");
        size_t value_length = value_end - value_start;
        strncpy(element->value, value_start, value_length);
        element->value[value_length] = '\0';
    }
}

void parse_json(const char *json, JsonObject *json_object) {
    size_t length = strlen(json);
    char *json_copy = (char *)malloc(length + 1);
    strcpy(json_copy, json);

    char *current_position = json_copy;
    while (*current_position) {
        JsonElement element;
        parse_element(current_position, &element);
        json_object->elements[json_object->size++] = element;

        current_position = strchr(current_position, ',');
        if (current_position) {
            current_position++;
        } else {
            break;
        }
    }

    free(json_copy);
}

void print_json(const JsonObject *json_object) {
    for (size_t i = 0; i < json_object->size; i++) {
        printf("Key: %s, Value: %s\n", json_object->elements[i].key, json_object->elements[i].value);
    }
}

int main() {
    const char *json_string = "{\"name\":\"John\", \"age\":30, \"city\":\"New York\"}";
    JsonObject json_object;
    json_object.size = 0;

    parse_json(json_string, &json_object);
    print_json(&json_object);

    return 0;
}