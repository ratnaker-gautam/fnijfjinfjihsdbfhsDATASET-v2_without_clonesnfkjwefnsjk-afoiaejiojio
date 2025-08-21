//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 256
#define MAX_JSON_LENGTH 2048

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JsonEntry;

typedef struct {
    JsonEntry entries[MAX_JSON_LENGTH / 2]; // assuming average size pairs in JSON
    int count;
} JsonObject;

void trimWhitespace(char *str) {
    // Function to trim leading and trailing white spaces from a string
    char *end;

    while (isspace((unsigned char)*str)) str++; // Trim leading whitespace
    if (*str == 0) return; // All spaces?
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--; // Trim trailing whitespace
    end[1] = '\0'; // Null terminate
}

void parseJson(const char *json_str, JsonObject *json_obj) {
    // Function to parse a JSON string into a JsonObject
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    const char *p = json_str;

    json_obj->count = 0;
    while (*p) {
        // Parse key
        if (*p == '"') { 
            p++;
            char *k = key;
            while (*p && *p != '"') {
                *k++ = *p++;
            }
            *k = '\0'; // Null terminate the key
            p++; // Move past the closing quote
            trimWhitespace(p);
        }

        // Verify we have a valid key
        if (*p != ':') {
            fprintf(stderr, "Invalid format: Expected ':' after key.\n");
            return;
        }
        p++; // Move past the colon
        trimWhitespace(p);

        // Parse value
        if (*p == '"') { 
            p++;
            char *v = value;
            while (*p && *p != '"') {
                *v++ = *p++;
            }
            *v = '\0'; // Null terminate the value
            p++; // Move past the closing quote
            trimWhitespace(p);
        }

        // Store the entry
        if (json_obj->count < (MAX_JSON_LENGTH / 2)) {
            strncpy(json_obj->entries[json_obj->count].key, key, MAX_KEY_LENGTH);
            strncpy(json_obj->entries[json_obj->count].value, value, MAX_VALUE_LENGTH);
            json_obj->count++;
        }
        
        // Check for a comma or end of object
        if (*p == ',') {
            p++; // Move past the comma
            trimWhitespace(p);
        } else if (*p == '}') {
            break; // End of JSON object
        } else {
            fprintf(stderr, "Invalid format: Expected ',' or '}'.\n");
            return;
        }
    }
}

void printJson(JsonObject *json_obj) {
    // Function to print the extracted key-value pairs in JSON format
    printf("{\n");
    for (int i = 0; i < json_obj->count; i++) {
        printf("  \"%s\": \"%s\"", json_obj->entries[i].key, json_obj->entries[i].value);
        if (i < json_obj->count - 1) printf(",\n");
    }
    printf("\n}\n");
}

int main() {
    const char *json_input = "{\"name\": \"Ada Lovelace\", \"age\": \"36\", \"occupation\": \"Mathematician\"}";
    JsonObject json_obj;

    parseJson(json_input, &json_obj);
    printJson(&json_obj);

    return 0;
}