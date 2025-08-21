//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef struct KeyValue {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    struct KeyValue *next;
} KeyValue;

KeyValue* parse_json(const char *json) {
    KeyValue *head = NULL;
    KeyValue *tail = NULL;

    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    char *ptr = (char *)json;

    while (*ptr) {
        // Skip whitespace
        while (*ptr == ' ' || *ptr == '\n' || *ptr == '\t') ptr++;

        if (*ptr == '{') {
            ptr++; // Move past the opening brace
            continue;
        } else if (*ptr == '}') {
            break; // End of JSON object
        }

        // Read the key
        if (*ptr == '"') {
            ptr++; // Move past the opening quote
            char *key_start = ptr;
            while (*ptr && *ptr != '"') ptr++;
            strncpy(key, key_start, ptr - key_start);
            key[ptr - key_start] = '\0';
            ptr++; // Move past closing quote
        }

        // Skip whitespace
        while (*ptr == ' ' || *ptr == ':') ptr++;

        // Read the value
        if (*ptr == '"') {
            ptr++; // Move past the opening quote
            char *value_start = ptr;
            while (*ptr && *ptr != '"') ptr++;
            strncpy(value, value_start, ptr - value_start);
            value[ptr - value_start] = '\0';
            ptr++; // Move past closing quote
        }

        // Create a new key-value pair
        KeyValue *new_entry = malloc(sizeof(KeyValue));
        if (!new_entry) {
            fprintf(stderr, "Memory allocation error\n");
            exit(EXIT_FAILURE);
        }

        strncpy(new_entry->key, key, MAX_KEY_SIZE);
        strncpy(new_entry->value, value, MAX_VALUE_SIZE);
        new_entry->next = NULL;

        // Append to the linked list
        if (head == NULL) {
            head = new_entry;
            tail = new_entry;
        } else {
            tail->next = new_entry;
            tail = new_entry;
        }

        // Skip whitespace for the next iteration
        while (*ptr == ' ' || *ptr == ',') ptr++;
    }

    return head;
}

void free_key_values(KeyValue *head) {
    KeyValue *current = head;
    while (current) {
        KeyValue *next = current->next;
        free(current);
        current = next;
    }
}

void print_key_values(const KeyValue *head) {
    const KeyValue *current = head;
    while (current) {
        printf("%s: %s\n", current->key, current->value);
        current = current->next;
    }
}

int main() {
    const char *json_string = "{\"name\": \"Alice\", \"age\": \"30\", \"city\": \"Wonderland\"}";

    KeyValue *parsed_json = parse_json(json_string);
    
    print_key_values(parsed_json);
    
    free_key_values(parsed_json);
    return 0;
}