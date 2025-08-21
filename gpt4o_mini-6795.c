//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} JsonKeyValue;

typedef struct {
    JsonKeyValue items[MAX_JSON_SIZE];
    size_t size;
} JsonObject;

void trim_whitespace(char *str) {
    char *end;

    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
}

int parse_json(const char *json_str, JsonObject *json_object) {
    const char *p = json_str;
    size_t index = 0;

    while (*p) {
        if (*p == '{') {
            p++;
            continue;
        }
        if (*p == '}') {
            break;
        }
        
        // Parse key
        if (*p == '"') {
            p++;
            char *key_start = (char *)p;
            while (*p && *p != '"') p++;
            if (*p != '"') return -1;  // Error: key should be closed by "
            strncpy(json_object->items[index].key, key_start, p - key_start);
            json_object->items[index].key[p - key_start] = '\0';
            p++; // move past closing quote

            // Skip whitespace and then expect a colon
            while (isspace((unsigned char)*p)) p++;
            if (*p != ':') return -1;  // Error: expected ':'
            p++; // move past colon

            // Skip whitespace and parse value
            while (isspace((unsigned char)*p)) p++;

            // Parse values: strings, numbers, true/false/null
            if (*p == '"') {
                p++;
                char *value_start = (char *)p;
                while (*p && *p != '"') p++;
                if (*p != '"') return -1;  // Error: value should be closed by "
                strncpy(json_object->items[index].value, value_start, p - value_start);
                json_object->items[index].value[p - value_start] = '\0';
                p++; // move past closing quote
            } else if (isdigit(*p) || *p == '-') {
                char *value_start = (char *)p;
                while (isdigit(*p) || *p == '-' || *p == '.') p++;
                strncpy(json_object->items[index].value, value_start, p - value_start);
                json_object->items[index].value[p - value_start] = '\0';
            } else if (strncmp(p, "true", 4) == 0) {
                strncpy(json_object->items[index].value, "true", 4);
                json_object->items[index].value[4] = '\0';
                p += 4;
            } else if (strncmp(p, "false", 5) == 0) {
                strncpy(json_object->items[index].value, "false", 5);
                json_object->items[index].value[5] = '\0';
                p += 5;
            } else if (strncmp(p, "null", 4) == 0) {
                strncpy(json_object->items[index].value, "null", 4);
                json_object->items[index].value[4] = '\0';
                p += 4;
            } else {
                return -1; // Error: unexpected value
            }

            index++;
            // Skip whitespace and expect a comma or closing brace
            while (isspace((unsigned char)*p)) p++;
            if (*p == ',') {
                p++; // move past comma
                continue;
            } else if (*p == '}') {
                break;
            } else {
                return -1; // Error: expected ',' or '}'
            }
        }
    }
    json_object->size = index;
    return 0;
}

void print_json(const JsonObject *json_object) {
    for (size_t i = 0; i < json_object->size; i++) {
        printf("Key: %s, Value: %s\n", json_object->items[i].key, json_object->items[i].value);
    }
}

int main() {
    const char *json_data = "{\"name\": \"John\", \"age\": 30, \"active\": true, \"address\": null}";
    JsonObject json_object = { .size = 0 };

    int result = parse_json(json_data, &json_object);
    if (result == 0) {
        printf("Parsed JSON successfully:\n");
        print_json(&json_object);
    } else {
        printf("Error parsing JSON!\n");
    }

    return 0;
}