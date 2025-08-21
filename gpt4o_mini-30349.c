//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_LENGTH 1024
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 100

typedef struct JsonNode {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    struct JsonNode* next;
} JsonNode;

JsonNode* createNode(const char* key, const char* value) {
    JsonNode* newNode = (JsonNode*)malloc(sizeof(JsonNode));
    strncpy(newNode->key, key, MAX_KEY_LENGTH);
    strncpy(newNode->value, value, MAX_VALUE_LENGTH);
    newNode->next = NULL;
    return newNode;
}

void freeList(JsonNode* head) {
    JsonNode* current = head;
    JsonNode* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
}

void trimWhitespace(char* str) {
    char* end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null-terminate after the last non-space character
    *(end + 1) = '\0';
}

int parseJson(const char* json, JsonNode** head) {
    const char* ptr = json;
    char key[MAX_KEY_LENGTH] = {0};
    char value[MAX_VALUE_LENGTH] = {0};

    while (*ptr) {
        // Skip whitespaces and commas
        while (*ptr && (isspace(*ptr) || *ptr == ',')) ptr++;

        // Check for the start of key
        if (*ptr == '"') {
            ptr++; // skip opening quote
            char* keyStart = ptr;
            while (*ptr && *ptr != '"') ptr++; // Find closing quote
            strncpy(key, keyStart, ptr - keyStart);
            key[ptr - keyStart] = '\0'; // Null-terminate the key
            ptr++; // skip closing quote
        }

        // Skip whitespaces
        while (*ptr && isspace(*ptr)) ptr++;

        // Expect a colon
        if (*ptr == ':') {
            ptr++; // skip colon
        }

        // Skip whitespaces
        while (*ptr && isspace(*ptr)) ptr++;

        // Check for the start of value
        if (*ptr == '"') {
            ptr++; // skip opening quote
            char* valueStart = ptr;
            while (*ptr && *ptr != '"') ptr++; // Find closing quote
            strncpy(value, valueStart, ptr - valueStart);
            value[ptr - valueStart] = '\0'; // Null-terminate the value
            ptr++; // skip closing quote

            // Create and append the node to the list
            JsonNode* newNode = createNode(key, value);
            newNode->next = *head;
            *head = newNode;
        }
    }
    return 0; // parsed successfully
}

void printJson(JsonNode* head) {
    JsonNode* current = head;
    while (current != NULL) {
        printf("%s: %s\n", current->key, current->value);
        current = current->next;
    }
}

int main() {
    const char* jsonInput = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";
    JsonNode* jsonList = NULL;

    printf("Parsing JSON...\n");
    if (parseJson(jsonInput, &jsonList) == 0) {
        printf("Parsed JSON successfully:\n");
        printJson(jsonList);
    } else {
        printf("Failed to parse JSON.\n");
    }

    // Clean up
    freeList(jsonList);
    return 0;
}