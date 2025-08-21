//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024

typedef struct Json {
    char *key;
    char *value;
    struct Json *next;
} Json;

// Function to create a new JSON node
Json* createJsonNode(char *key, char *value) {
    Json *node = (Json *)malloc(sizeof(Json));
    node->key = strdup(key);
    node->value = strdup(value);
    node->next = NULL;
    return node;
}

// Function to free the JSON linked list
void freeJson(Json *json) {
    while (json) {
        Json *temp = json;
        json = json->next;
        free(temp->key);
        free(temp->value);
        free(temp);
    }
}

// Function to parse a simple JSON string
Json* parseJson(const char *jsonString) {
    Json *head = NULL, *tail = NULL;
    char key[MAX_SIZE] = {0};
    char value[MAX_SIZE] = {0};

    const char *ptr = jsonString;
    while (*ptr) {
        // Skip whitespace
        while (isspace(*ptr)) ptr++;

        // Expecting key
        if (*ptr == '"') {
            ptr++;
            int i = 0;
            while (*ptr != '"') {
                if (*ptr == '\\') ptr++; // Skip escaped characters
                key[i++] = *ptr++;
            }
            key[i] = '\0';
            ptr++; // Skip closing quote
        }

        // Skip whitespace
        while (isspace(*ptr)) ptr++;

        // Expecting colon
        if (*ptr != ':') {
            fprintf(stderr, "Error: Expected ':' after key\n");
            freeJson(head);
            return NULL;
        }
        ptr++; // Skip colon

        // Skip whitespace
        while (isspace(*ptr)) ptr++;

        // Expecting value
        if (*ptr == '"') {
            ptr++;
            int i = 0;
            while (*ptr != '"') {
                if (*ptr == '\\') ptr++; // Skip escaped characters
                value[i++] = *ptr++;
            }
            value[i] = '\0';
            ptr++; // Skip closing quote
        } else {
            // Handle non-string values (for now we only expect strings)
            fprintf(stderr, "Error: Expected string value\n");
            freeJson(head);
            return NULL;
        }

        // Create a new JSON node
        Json *newNode = createJsonNode(key, value);
        
        // Link it to the list
        if (!head) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }

        // Clear key and value for the next iteration
        memset(key, 0, sizeof(key));
        memset(value, 0, sizeof(value));
    }
    
    return head;
}

// Function to print the parsed JSON
void printJson(Json *json) {
    while (json) {
        printf("Key: %s, Value: %s\n", json->key, json->value);
        json = json->next;
    }
}

int main() {
    // Surprise! Here is an example JSON string
    const char *jsonString = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";

    printf("Parsing JSON string: %s\n\n", jsonString);

    // Parse the JSON
    Json *jsonList = parseJson(jsonString);
    
    // Check if parsing was successful
    if (jsonList) {
        printf("Parsed JSON:\n");
        printJson(jsonList);
        // Free the allocated memory
        freeJson(jsonList);
    } else {
        printf("Failed to parse JSON.\n");
    }

    return 0;
}