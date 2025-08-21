//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Parse JSON object
int parseObject(char **json) {
    int count = 0;
    while (**json != '}') {
        // Skip whitespace
        while (**json == ' ' || **json == '\t' || **json == '\n' || **json == '\r') {
            *json += 1;
        }
        // Parse key
        char *key = *json;
        while (**json != ':') {
            *json += 1;
        }
        *json += 1;
        while (**json == ' ' || **json == '\t' || **json == '\n' || **json == '\r') {
            *json += 1;
        }
        // Parse value
        int value = parseValue(*json);
        printf("%s: %d\n", key, value);
        count++;
        // Skip comma
        while (**json != ',' && **json != '}') {
            *json += 1;
        }
        if (**json == ',') {
            *json += 1;
        }
    }
    *json += 1;
    return count;
}

// Parse JSON array
int parseArray(char **json) {
    int count = 0;
    while (**json != ']') {
        // Skip whitespace
        while (**json == ' ' || **json == '\t' || **json == '\n' || **json == '\r') {
            *json += 1;
        }
        // Parse value
        int value = parseValue(*json);
        printf("%d\n", value);
        count++;
        // Skip comma
        while (**json != ',' && **json != ']') {
            *json += 1;
        }
        if (**json == ',') {
            *json += 1;
        }
    }
    *json += 1;
    return count;
}

// Parse JSON value
int parseValue(char *json) {
    int value;
    if (*json == '"') {
        // Parse string
        json += 1;
        while (*json != '"') {
            json += 1;
        }
        json += 1;
    } else if (*json == '{') {
        // Parse object
        json += 1;
        parseObject(&json);
    } else if (*json == '[') {
        // Parse array
        json += 1;
        parseArray(&json);
    } else {
        // Parse number
        value = atoi(json);
    }
    return value;
}

// Parse JSON string
int parseJSON(char *json) {
    // Skip whitespace
    while (*json == ' ' || *json == '\t' || *json == '\n' || *json == '\r') {
        json += 1;
    }
    // Parse value
    int value = parseValue(json);
    return value;
}

int main() {
    // Example JSON string
    char *json = "{\"name\": \"John Doe\", \"age\": 30, \"friends\": [1, 2, 3]}";

    // Parse JSON string
    int value = parseJSON(json);

    // Print result
    printf("Parsed JSON: %d\n", value);

    return 0;
}