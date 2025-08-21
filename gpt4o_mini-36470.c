//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair pairs[MAX_ENTRIES];
    int size;
} JSONObject;

void trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate the trimmed string
    *(end + 1) = '\0';
}

int parse_json(JSONObject *obj, const char *json_string) {
    const char *ptr = json_string;
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];

    obj->size = 0;

    while (*ptr) {
        // Skip whitespace
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        // Check for the start of a key
        if (*ptr == '"') {
            ptr++; // skip the opening quote
            char *key_ptr = key;
            while (*ptr && *ptr != '"') {
                *key_ptr++ = *ptr++;
            }
            *key_ptr = '\0';
            ptr++; // skip the closing quote

            // Skip whitespace and expect colon
            while (*ptr && isspace(*ptr)) ptr++;
            if (*ptr != ':') return -1; // Error if not a colon
            ptr++; // Skip the colon

            // Skip whitespace and check for the start of a value
            while (*ptr && isspace(*ptr)) ptr++;
            if (*ptr == '"') {
                ptr++; // Skip the opening quote
                char *value_ptr = value;
                while (*ptr && *ptr != '"') {
                    *value_ptr++ = *ptr++;
                }
                *value_ptr = '\0';
                ptr++; // Skip the closing quote
            } else {
                return -1; // Error if not a string
            }

            // Store the key-value pair in the JSON object
            if (obj->size < MAX_ENTRIES) {
                strncpy(obj->pairs[obj->size].key, key, MAX_KEY_LENGTH);
                strncpy(obj->pairs[obj->size].value, value, MAX_VALUE_LENGTH);
                obj->size++;
            } else {
                return -1; // Error if too many entries
            }
        }

        // Skip to next character
        while (*ptr && *ptr != ',' && *ptr != '}') ptr++;
        if (*ptr == ',') ptr++; // Skip the comma
        else if (*ptr == '}') break; // End of JSON object
    }

    return 0; // Success
}

void print_json(const JSONObject *obj) {
    printf("{\n");
    for (int i = 0; i < obj->size; i++) {
        printf("  \"%s\": \"%s\"", obj->pairs[i].key, obj->pairs[i].value);
        if (i < obj->size - 1) printf(",");
        printf("\n");
    }
    printf("}\n");
}

int main() {
    const char *json_string = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";
    JSONObject json_obj;

    if (parse_json(&json_obj, json_string) == 0) {
        print_json(&json_obj);
    } else {
        fprintf(stderr, "Failed to parse JSON string.\n");
    }

    return 0;
}