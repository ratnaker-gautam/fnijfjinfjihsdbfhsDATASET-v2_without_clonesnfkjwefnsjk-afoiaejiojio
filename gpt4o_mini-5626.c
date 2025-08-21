//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_STRING 1024
#define MAX_KEY_LENGTH 128
#define MAX_VALUE_LENGTH 512

typedef enum {
    JSON_SUCCESS,
    JSON_INVALID_FORMAT,
    JSON_KEY_NOT_FOUND
} JsonResult;

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JsonPair;

// Function to trim whitespace from both ends of a string
char* trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char) *str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char) *end)) end--;

    *(end + 1) = '\0';

    return str;
}

// Function to parse a JSON string
JsonResult parse_json(const char *json_str, JsonPair *pairs, int *pair_count) {
    const char *key_start, *key_end;
    const char *value_start, *value_end;
    char key[MAX_KEY_LENGTH], value[MAX_VALUE_LENGTH];
    int count = 0;

    const char *ptr = json_str;

    while (*ptr) {
        // Find the key
        if (*ptr == '\"') {
            key_start = ++ptr;
            while (*ptr && *ptr != '\"') ptr++;
            key_end = ptr;
            strncpy(key, key_start, key_end - key_start);
            key[key_end - key_start] = '\0';

            ptr++;  // Move past the closing quote
            while (*ptr && (*ptr == ' ' || *ptr == ':')) ptr++;  // Skip whitespace and colon

            if (*ptr != '\"') {
                return JSON_INVALID_FORMAT;  // Value must be a string
            }

            // Find the value
            value_start = ++ptr;
            while (*ptr && *ptr != '\"') ptr++;
            value_end = ptr;
            strncpy(value, value_start, value_end - value_start);
            value[value_end - value_start] = '\0';

            // Store the key-value pair
            strcpy(pairs[count].key, trim_whitespace(key));
            strcpy(pairs[count].value, trim_whitespace(value));
            count++;

            // Move past the closing quote
            ptr++;  
        } else {
            ptr++;
        }
    }

    *pair_count = count;
    return JSON_SUCCESS;
}

// Function to retrieve a value by key
JsonResult get_json_value(const JsonPair *pairs, int pair_count, const char *key, char *value) {
    for (int i = 0; i < pair_count; i++) {
        if (strcmp(pairs[i].key, key) == 0) {
            strcpy(value, pairs[i].value);
            return JSON_SUCCESS;
        }
    }
    return JSON_KEY_NOT_FOUND;
}

int main() {
    const char *json_string = "{\"name\":\"John Doe\", \"age\":\"30\", \"city\":\"New York\"}";
    JsonPair pairs[MAX_JSON_STRING];
    int pair_count = 0;

    JsonResult result = parse_json(json_string, pairs, &pair_count);

    if (result == JSON_SUCCESS) {
        printf("Parsed JSON successfully!\n");
        char value[MAX_VALUE_LENGTH];
        if (get_json_value(pairs, pair_count, "name", value) == JSON_SUCCESS) {
            printf("Value for 'name': %s\n", value);
        } else {
            printf("Key 'name' not found.\n");
        }

        if (get_json_value(pairs, pair_count, "age", value) == JSON_SUCCESS) {
            printf("Value for 'age': %s\n", value);
        } else {
            printf("Key 'age' not found.\n");
        }

        if (get_json_value(pairs, pair_count, "city", value) == JSON_SUCCESS) {
            printf("Value for 'city': %s\n", value);
        } else {
            printf("Key 'city' not found.\n");
        }

        if (get_json_value(pairs, pair_count, "country", value) == JSON_SUCCESS) {
            printf("Value for 'country': %s\n", value);
        } else {
            printf("Key 'country' not found.\n");
        }
    } else {
        printf("Failed to parse JSON: Invalid format.\n");
    }

    return 0;
}