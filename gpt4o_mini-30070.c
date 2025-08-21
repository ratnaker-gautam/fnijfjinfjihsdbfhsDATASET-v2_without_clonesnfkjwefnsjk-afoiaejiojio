//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 4096
#define MAX_KEY_SIZE 128
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

typedef struct {
    KeyValue pairs[MAX_JSON_SIZE / 2]; // assuming average of 2 key-value pairs per line
    int count;
} JsonObject;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
}

int parse_json(const char *json, JsonObject *json_object) {
    const char *p = json;
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    int in_key = 1, in_value = 0;

    json_object->count = 0;

    while (*p) {
        if (*p == '"') {
            if (in_key) {
                p++; // skip quote
                char *key_start = key;
                while (*p && *p != '"') {
                    *key_start++ = *p++;
                }
                *key_start = '\0';
                in_key = 0;
                in_value = 1; // now expect a value
            } else if (in_value) {
                p++; // skip quote
                char *value_start = value;
                while (*p && *p != '"') {
                    *value_start++ = *p++;
                }
                *value_start = '\0';
                strcpy(json_object->pairs[json_object->count].key, key);
                strcpy(json_object->pairs[json_object->count].value, value);
                json_object->count++;
                in_key = 1; // back to expecting a key
                in_value = 0;
            }
        }
        p++;
    }
    return 1; // success
}

void print_json(const JsonObject *json_object) {
    for (int i = 0; i < json_object->count; i++) {
        printf("Key: %s, Value: %s\n", json_object->pairs[i].key, json_object->pairs[i].value);
    }
}

void multiplayer_game_simulation() {
    printf("Multiplayer Game Simulation\n");
    printf("1. Player 1: Create JSON\n");
    printf("2. Player 2: Parse JSON\n");
    printf("Select an action: ");
}

int main() {
    char json[MAX_JSON_SIZE] = "{\"name\":\"John\",\"age\":\"30\",\"city\":\"New York\"}";
    JsonObject json_object;

    multiplayer_game_simulation();

    if (parse_json(json, &json_object)) {
        print_json(&json_object);
    } else {
        printf("Failed to parse JSON\n");
    }

    return 0;
}