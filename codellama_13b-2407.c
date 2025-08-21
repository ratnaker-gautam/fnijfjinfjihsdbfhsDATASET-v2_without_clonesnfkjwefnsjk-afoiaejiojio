//Code Llama-13B DATASET v1.0 Category: Building a JSON Parser ; Style: secure
/*
 * Building a JSON Parser in a Secure Style
 *
 * This program demonstrates how to parse a JSON string in a secure way.
 * It uses a combination of `strtok` and `strncmp` to safely extract the
 * individual tokens and check their values.
 */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Function to parse a JSON string and return a boolean value indicating
// whether the string is a valid JSON or not.
bool is_json_valid(const char *json) {
    // Check if the JSON string is not NULL
    if (json == NULL) {
        return false;
    }

    // Check if the JSON string starts with a bracket
    if (json[0] != '{') {
        return false;
    }

    // Check if the JSON string ends with a bracket
    if (json[strlen(json) - 1] != '}') {
        return false;
    }

    // Check if the JSON string contains any invalid characters
    for (int i = 1; i < strlen(json) - 1; i++) {
        if (!isalnum(json[i]) && json[i] != ':' && json[i] != ',' && json[i] != '"') {
            return false;
        }
    }

    // Check if the JSON string contains any invalid key-value pairs
    char *key = strtok(json, ":");
    while (key != NULL) {
        // Check if the key is not a valid string
        if (key[0] != '"') {
            return false;
        }

        // Check if the value is not a valid string
        char *value = strtok(NULL, ",");
        if (value[0] != '"') {
            return false;
        }

        // Check if the value contains any invalid characters
        for (int i = 1; i < strlen(value) - 1; i++) {
            if (!isalnum(value[i])) {
                return false;
            }
        }

        // Check if the key-value pair contains any invalid characters
        for (int i = 0; i < strlen(key) - 1; i++) {
            if (!isalnum(key[i])) {
                return false;
            }
        }

        key = strtok(NULL, ":");
    }

    return true;
}

int main() {
    // Test the is_json_valid function with some valid and invalid JSON strings
    const char *valid_json = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    const char *invalid_json1 = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    const char *invalid_json2 = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"";

    if (is_json_valid(valid_json)) {
        printf("JSON string is valid\n");
    } else {
        printf("JSON string is invalid\n");
    }

    if (is_json_valid(invalid_json1)) {
        printf("JSON string is valid\n");
    } else {
        printf("JSON string is invalid\n");
    }

    if (is_json_valid(invalid_json2)) {
        printf("JSON string is valid\n");
    } else {
        printf("JSON string is invalid\n");
    }

    return 0;
}