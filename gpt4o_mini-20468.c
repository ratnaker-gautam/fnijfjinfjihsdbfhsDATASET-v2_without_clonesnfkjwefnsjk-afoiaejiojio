//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024

typedef struct {
    char key[MAX_BUFFER];
    char value[MAX_BUFFER];
} JsonPair;

typedef struct {
    JsonPair *pairs;
    size_t count;
} JsonObject;

void trimwhitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char) *str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char) *end)) end--;

    *(end + 1) = '\0';
}

JsonObject parse_json(const char *json) {
    JsonObject jsonObject;
    jsonObject.count = 0;
    jsonObject.pairs = malloc(MAX_BUFFER * sizeof(JsonPair));

    if (jsonObject.pairs == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    char *jsonCopy = strdup(json);
    char *ptr = jsonCopy, *keyStart, *valueStart;

    while (*ptr) {
        while (*ptr && *ptr != '\"') ptr++; // Find starting quote of key
        keyStart = ++ptr; // Move past the quote

        while (*ptr && *ptr != '\"') ptr++; // Find ending quote of key
        if (!*ptr) break; // Exit if no closing quote

        *ptr++ = '\0'; // Null-terminate the key
        trimwhitespace(keyStart);
        strcpy(jsonObject.pairs[jsonObject.count].key, keyStart);
        
        while (*ptr && (*ptr != ':' && *ptr != ',')) ptr++; // Find colon
        if (*ptr == ':') ptr++; // Move past the colon

        while (*ptr && isspace((unsigned char)*ptr)) ptr++; // Skip whitespace

        valueStart = ptr; // Start of the value

        if (*ptr == '\"') { // If the value is a string
            ptr++; // Skip the leading quote
            valueStart = ptr; // Adjust the start point for value
            while (*ptr && *ptr != '\"') ptr++; // Find ending quote
            if (!*ptr) break; // Exit if no closing quote
        } else { // Otherwise, find the next comma or closing brace
            while (*ptr && *ptr != ',' && *ptr != '}') ptr++;
        }

        *ptr = '\0'; // Null-terminate the value

        if (*valueStart == '\"') {
            trimwhitespace(valueStart);
            strcpy(jsonObject.pairs[jsonObject.count].value, valueStart);
            trimwhitespace(jsonObject.pairs[jsonObject.count].value);
        } else {
            strcpy(jsonObject.pairs[jsonObject.count].value, valueStart);
            trimwhitespace(jsonObject.pairs[jsonObject.count].value);
        }

        jsonObject.count++;

        if (*ptr == ',') ptr++; // Move past the comma
    }

    free(jsonCopy);
    return jsonObject;
}

void print_json(JsonObject jsonObject) {
    for (size_t i = 0; i < jsonObject.count; i++) {
        printf("Key: '%s', Value: '%s'\n", jsonObject.pairs[i].key, jsonObject.pairs[i].value);
    }
}

void free_json(JsonObject jsonObject) {
    free(jsonObject.pairs);
}

int main() {
    const char *jsonString = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";

    printf("Parsing JSON:\n");
    JsonObject jsonObject = parse_json(jsonString);
    
    print_json(jsonObject);

    free_json(jsonObject);
    return 0;
}