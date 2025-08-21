//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    JSON_NULL,
    JSON_BOOLEAN,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT
} JsonType;

typedef struct JsonValue {
    JsonType type;
    union {
        int boolean;  // For JSON true/false
        double number; // For JSON numbers
        char *string;  // For JSON strings
        struct JsonValue *array;  // For JSON arrays
        struct {
            char **keys;       // Array for keys in JSON object
            struct JsonValue *values; // Values corresponding to keys
        } object;
    } value;
} JsonValue;

void skipWhitespace(const char **input) {
    while (isspace(**input)) {
        (*input)++;
    }
}

JsonValue parseJsonValue(const char **input);

JsonValue parseJsonNull(const char **input) {
    const char *start = *input;
    if (strncmp(start, "null", 4) == 0) {
        *input += 4;
        JsonValue value;
        value.type = JSON_NULL;
        return value;
    }
    fprintf(stderr, "Error parsing null\n");
    exit(EXIT_FAILURE);
}

JsonValue parseJsonBoolean(const char **input) {
    const char *start = *input;
    JsonValue value;
    if (strncmp(start, "true", 4) == 0) {
        *input += 4;
        value.type = JSON_BOOLEAN;
        value.value.boolean = 1;
    } else if (strncmp(start, "false", 5) == 0) {
        *input += 5;
        value.type = JSON_BOOLEAN;
        value.value.boolean = 0;
    } else {
        fprintf(stderr, "Error parsing boolean\n");
        exit(EXIT_FAILURE);
    }
    return value;
}

JsonValue parseJsonNumber(const char **input) {
    const char *start = *input;
    while (isdigit(**input) || **input == '.' || **input == '-' || **input == '+') {
        (*input)++;
    }
    
    size_t length = *input - start;
    char *numberStr = (char *)malloc(length + 1);
    strncpy(numberStr, start, length);
    numberStr[length] = '\0';

    JsonValue value;
    value.type = JSON_NUMBER;
    value.value.number = strtod(numberStr, NULL);
    free(numberStr);
    return value;
}

JsonValue parseJsonString(const char **input) {
    if (**input != '\"') {
        fprintf(stderr, "Error parsing string\n");
        exit(EXIT_FAILURE);
    }
    (*input)++;
    
    const char *start = *input;
    while (**input && **input != '\"') {
        if (**input == '\\') { // Skip escaped characters
            (*input)++;
        }
        (*input)++;
    }

    if (**input != '\"') {
        fprintf(stderr, "Error: Unfinished string\n");
        exit(EXIT_FAILURE);
    }
    size_t length = *input - start;
    char *string = (char *)malloc(length + 1);
    strncpy(string, start, length);
    string[length] = '\0';
    (*input)++;

    JsonValue value;
    value.type = JSON_STRING;
    value.value.string = string;
    return value;
}

JsonValue parseJsonArray(const char **input) {
    JsonValue value;
    value.type = JSON_ARRAY;

    // Array parsing logic goes here (not fully implemented for brevity)
    
    return value;
}

JsonValue parseJsonObject(const char **input) {
    JsonValue value;
    value.type = JSON_OBJECT;

    // Object parsing logic goes here (not fully implemented for brevity)

    return value;
}

JsonValue parseJsonValue(const char **input) {
    skipWhitespace(input);
    switch (**input) {
        case 'n': return parseJsonNull(input);
        case 't': 
        case 'f': return parseJsonBoolean(input);
        case '"': return parseJsonString(input);
        case '[': return parseJsonArray(input);
        case '{': return parseJsonObject(input);
        default:
            if (isdigit(**input) || **input == '-') {
                return parseJsonNumber(input);
            }
    }
    fprintf(stderr, "Error parsing JSON value\n");
    exit(EXIT_FAILURE);
}

void printJsonValue(JsonValue value) {
    switch (value.type) {
        case JSON_NULL: printf("null\n"); break;
        case JSON_BOOLEAN: printf(value.value.boolean ? "true\n" : "false\n"); break;
        case JSON_NUMBER: printf("%f\n", value.value.number); break;
        case JSON_STRING: printf("%s\n", value.value.string); free(value.value.string); break;
        case JSON_ARRAY: // Print array (to implement)
            printf("[Array Element Count: NOT IMPLEMENTED]\n"); 
            break;
        case JSON_OBJECT: // Print object (to implement)
            printf("{Object Keys Count: NOT IMPLEMENTED}\n");
            break;
    }
}

int main() {
    const char *jsonInput = "{\"key\": \"value\", \"boolean\": true, \"array\": [1, 2, 3]}";
    const char *inputPtr = jsonInput;

    JsonValue parsedValue = parseJsonValue(&inputPtr);
    printJsonValue(parsedValue);
    
    return 0;
}