//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024

typedef struct {
    char key[50];
    char value[100];
} JsonPair;

typedef struct {
    JsonPair pairs[MAX_JSON_SIZE / 2];
    int count;
} JsonObject;

// Function prototypes
void parseJson(const char *jsonString, JsonObject *jsonObject);
void trimWhitespace(char *str);
void printJsonObject(const JsonObject *jsonObject);

int main() {
    printf("Welcome to the JSON Parser!\n");
    
    // Sample JSON string
    const char *jsonString = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    JsonObject jsonObject;
    jsonObject.count = 0; // Initialize count

    printf("Parsing JSON: %s\n", jsonString);
    parseJson(jsonString, &jsonObject);
    printJsonObject(&jsonObject);

    return 0;
}

// Function to parse a JSON string
void parseJson(const char *jsonString, JsonObject *jsonObject) {
    char *jsonCopy = strdup(jsonString); // Duplicate the JSON string for manipulation
    if (!jsonCopy) {
        fprintf(stderr, "Memory allocation failed!\n");
        return;
    }

    char *key = NULL;
    char *value = NULL;
    char *current = jsonCopy;

    while (*current) {
        // Find the key
        while (isspace(*current)) current++;
        if (*current == '{') current++; // Skip opening brace

        // Key
        if (*current == '"') {
            current++; // Skip opening quote
            key = current; // Store starting position of key
            while (*current && *current != '"') current++;
            if (*current) {
                *current = '\0'; // Null terminate the key string
                current++; // Move past closing quote
            }
        }

        // Skip whitespace and the colon
        while (isspace(*current)) current++;
        if (*current == ':') current++; // Skip colon
        while (isspace(*current)) current++;

        // Value
        if (*current == '"') {
            current++; // Skip opening quote
            value = current; // Store starting position of value
            while (*current && *current != '"') current++;
            if (*current) {
                *current = '\0'; // Null terminate the value string
                current++; // Move past closing quote
            }
        }

        // Store key-value pair in JsonObject
        if (key && value) {
            strcpy(jsonObject->pairs[jsonObject->count].key, key);
            strcpy(jsonObject->pairs[jsonObject->count].value, value);
            jsonObject->count++;
            key = value = NULL; // Reset for the next pair
        }

        // Skip whitespace and check for the end
        while (isspace(*current)) current++;
        if (*current == '}') break; // Stop if we find closing brace
    }

    free(jsonCopy); // Clean up
}

// Function to print parsed JSON object
void printJsonObject(const JsonObject *jsonObject) {
    printf("Parsed JSON Object:\n");
    for (int i = 0; i < jsonObject->count; i++) {
        printf("  %s : %s\n", jsonObject->pairs[i].key, jsonObject->pairs[i].value);
    }
}