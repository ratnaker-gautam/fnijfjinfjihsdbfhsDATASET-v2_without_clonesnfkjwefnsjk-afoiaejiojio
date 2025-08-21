//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 512
#define MAX_OBJECTS 100

// Structure to hold a key-value pair
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JsonPair;

// Structure to represent a JSON object
typedef struct {
    JsonPair pairs[MAX_OBJECTS];
    int pairCount;
} JsonObject;

// Function to trim whitespace from both ends of a string
char *trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null-terminate the trimmed string
    *(end + 1) = '\0';

    return str;
}

// Function to parse a JSON object string
JsonObject parse_json_object(const char *json) {
    JsonObject jsonObject;
    jsonObject.pairCount = 0;

    // Pointer to current position in the JSON string
    const char *ptr = json;

    // Skip the opening brace
    if (*ptr == '{') {
        ptr++;
    }

    while (*ptr) {
        // Skip whitespace
        ptr = trim_whitespace((char *)ptr);

        // Check for end of object
        if (*ptr == '}') {
            break;
        }

        // Check for key
        if (*ptr != '"') {
            fprintf(stderr, "Error: Expected string key\n");
            exit(EXIT_FAILURE);
        }
        ptr++; // skip opening quote

        // Read key
        char key[MAX_KEY_LENGTH];
        char *keyPtr = key;
        while (*ptr && *ptr != '"') {
            *keyPtr++ = *ptr++;
        }
        *keyPtr = '\0'; // Null-terminate the string

        ptr++; // skip closing quote
        ptr = trim_whitespace((char *)ptr);

        // Check for colon
        if (*ptr != ':') {
            fprintf(stderr, "Error: Expected ':' after key\n");
            exit(EXIT_FAILURE);
        }
        ptr++; // skip colon
        ptr = trim_whitespace((char *)ptr);

        // Check for value
        if (*ptr == '"') {
            ptr++; // skip opening quote
            char value[MAX_VALUE_LENGTH];
            char *valuePtr = value;

            while (*ptr && *ptr != '"') {
                *valuePtr++ = *ptr++;
            }
            *valuePtr = '\0'; // Null-terminate the string
            ptr++; // skip closing quote
            strncpy(jsonObject.pairs[jsonObject.pairCount].value, value, MAX_VALUE_LENGTH);
        } else if (isdigit(*ptr) || (*ptr == '-' && isdigit(*(ptr + 1)))) {
            // Read numeric value
            char value[MAX_VALUE_LENGTH];
            char *valuePtr = value;

            while (isdigit(*ptr) || *ptr == '-' || *ptr == '.') {
                *valuePtr++ = *ptr++;
            }
            *valuePtr = '\0'; // Null-terminate the string
            strncpy(jsonObject.pairs[jsonObject.pairCount].value, value, MAX_VALUE_LENGTH);
        } else {
            fprintf(stderr, "Error: Expected string or number value\n");
            exit(EXIT_FAILURE);
        }

        // Store key-value pair
        strncpy(jsonObject.pairs[jsonObject.pairCount].key, key, MAX_KEY_LENGTH);
        jsonObject.pairCount++;

        ptr = trim_whitespace((char *)ptr);

        // Check for comma or closing brace
        if (*ptr == ',') {
            ptr++; // skip comma
        } else if (*ptr == '}') {
            break; // end of object
        } else {
            fprintf(stderr, "Error: Expected ',' or '}'\n");
            exit(EXIT_FAILURE);
        }
    }

    return jsonObject;
}

// Function to print JSON object
void print_json_object(JsonObject jsonObject) {
    for (int i = 0; i < jsonObject.pairCount; i++) {
        printf("\"%s\": \"%s\"\n", jsonObject.pairs[i].key, jsonObject.pairs[i].value);
    }
}

int main() {
    const char *json = "{\"name\":\"John\", \"age\":\"30\", \"city\":\"New York\"}";

    JsonObject jsonObject = parse_json_object(json);
    print_json_object(jsonObject);

    return 0;
}