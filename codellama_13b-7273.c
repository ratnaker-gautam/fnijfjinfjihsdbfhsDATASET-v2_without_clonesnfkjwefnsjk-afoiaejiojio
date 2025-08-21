//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: configurable
/*
 * Building a JSON Parser example program in a configurable style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the JSON object
typedef struct {
    char* key;
    char* value;
    struct JSON* next;
} JSON;

// Define the JSON parser function
void parse_json(const char* json_str) {
    JSON* json = NULL;
    char* key = NULL;
    char* value = NULL;
    char* tmp = NULL;
    int i = 0;

    // Loop through the JSON string and parse the key-value pairs
    while (json_str[i] != '\0') {
        // Skip any whitespace characters
        while (json_str[i] == ' ' || json_str[i] == '\n' || json_str[i] == '\t') {
            i++;
        }

        // Check if the next character is a quote
        if (json_str[i] == '"') {
            // Allocate memory for the key and value
            key = malloc(sizeof(char) * 100);
            value = malloc(sizeof(char) * 100);

            // Parse the key
            i++;
            while (json_str[i] != '"') {
                key[i - 1] = json_str[i];
                i++;
            }
            key[i - 1] = '\0';

            // Parse the value
            i++;
            while (json_str[i] != '"') {
                value[i - 1] = json_str[i];
                i++;
            }
            value[i - 1] = '\0';

            // Add the key-value pair to the JSON object
            JSON* new_json = malloc(sizeof(JSON));
            new_json->key = key;
            new_json->value = value;
            new_json->next = json;
            json = new_json;

            // Free the temporary memory
            free(key);
            free(value);
        }
    }

    // Print the JSON object
    while (json != NULL) {
        printf("%s: %s\n", json->key, json->value);
        json = json->next;
    }
}

int main() {
    // Test the JSON parser with a sample JSON string
    char* json_str = "{\"name\": \"John\", \"age\": 30, \"city\": \"New York\"}";
    parse_json(json_str);

    return 0;
}