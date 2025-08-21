//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_ELEMENTS 100

typedef struct JsonElement {
    char key[MAX_BUFFER];
    char value[MAX_BUFFER];
} JsonElement;

typedef struct JsonObject {
    JsonElement elements[MAX_ELEMENTS];
    int element_count;
} JsonObject;

// Function declarations
JsonObject parse_json(const char *json_string);
void trim_whitespace(char *str);
void print_json(const JsonObject *json_obj);

// Main function
int main() {
    char json_input[MAX_BUFFER];

    // Sample JSON input
    strcpy(json_input, "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}");

    // Parse JSON string into JsonObject
    JsonObject json_obj = parse_json(json_input);

    // Print parsed JSON object
    print_json(&json_obj);

    return 0;
}

// Function to parse JSON string into JsonObject structure
JsonObject parse_json(const char *json_string) {
    JsonObject json_obj;
    json_obj.element_count = 0;

    const char *ptr = json_string;
    char key[MAX_BUFFER];
    char value[MAX_BUFFER];

    while (*ptr) {
        // Skip whitespace
        while (isspace(*ptr)) ptr++;

        // Check for opening brace
        if (*ptr == '{') {
            ptr++;
            continue;
        }

        // Key extraction
        if (*ptr == '\"') {
            ptr++;
            char *key_start = ptr;
            while (*ptr && *ptr != '\"') ptr++;
            strncpy(key, key_start, ptr - key_start);
            key[ptr - key_start] = '\0';
            ptr++;

            // Skip whitespace and colon
            while (isspace(*ptr) || *ptr == ':') ptr++;

            // Value extraction
            if (*ptr == '\"') {
                ptr++;
                char *value_start = ptr;
                while (*ptr && *ptr != '\"') ptr++;
                strncpy(value, value_start, ptr - value_start);
                value[ptr - value_start] = '\0';
                ptr++;
            }

            // Save key-value pair in JsonObject
            strcpy(json_obj.elements[json_obj.element_count].key, key);
            strcpy(json_obj.elements[json_obj.element_count].value, value);
            json_obj.element_count++;
        }

        // Skip to next comma or closing brace
        while (*ptr && (*ptr != ',' && *ptr != '}')) ptr++;
        if (*ptr == ',') ptr++; // Move past the comma
    }

    return json_obj;
}

// Function to trim whitespace from the beginning and end of a string
void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate after trimming
    *(end + 1) = '\0';
}

// Function to print the JsonObject in a readable format
void print_json(const JsonObject *json_obj) {
    printf("{\n");
    for (int i = 0; i < json_obj->element_count; i++) {
        printf("  \"%s\": \"%s\"", json_obj->elements[i].key, json_obj->elements[i].value);
        if (i < json_obj->element_count - 1) {
            printf(",");
        }
        printf("\n");
    }
    printf("}\n");
}