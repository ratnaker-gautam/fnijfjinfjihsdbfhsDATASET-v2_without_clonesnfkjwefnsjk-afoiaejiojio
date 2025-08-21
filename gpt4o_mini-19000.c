//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

// Struct to hold parsed JSON data
typedef struct JSONValue {
    char *key;
    char *value;
    struct JSONValue *next;
} JSONValue;

// Function to trim whitespace from a string
char *trim_whitespace(char *str) {
    char *end;

    // Trim leading whitespace
    while (isspace((unsigned char)*str)) str++;

    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Null terminate the trimmed string
    *(end + 1) = '\0';
    return str;
}

// Function to create a new JSONValue struct
JSONValue *create_json_value(char *key, char *value) {
    JSONValue *new_value = (JSONValue *)malloc(sizeof(JSONValue));
    new_value->key = strdup(key);
    new_value->value = strdup(value);
    new_value->next = NULL;
    return new_value;
}

// Function to parse JSON string
JSONValue *parse_json(const char *json_str) {
    JSONValue *head = NULL, *current = NULL;
    char key[BUFFER_SIZE];
    char value[BUFFER_SIZE];
    const char *p = json_str;

    while (*p) {
        // Skip white space
        if (isspace((unsigned char)*p)) {
            p++;
            continue;
        }

        // Read key
        if (*p == '"') {
            p++;
            char *key_ptr = key;
            while (*p && *p != '"') {
                *key_ptr++ = *p++;
            }
            *key_ptr = '\0';
            p++; // Move past the closing quote
            
            // Skip ':'
            while (*p && *p != ':') p++;
            p++; // Move past ':'

            // Read value
            if (*p == '"') {
                p++;
                char *value_ptr = value;
                while (*p && *p != '"') {
                    *value_ptr++ = *p++;
                }
                *value_ptr = '\0';
                p++; // Move past the closing quote
                
                // Create new JSONValue
                JSONValue *new_value = create_json_value(trim_whitespace(key), trim_whitespace(value));

                if (head == NULL) {
                    head = new_value;
                } else {
                    current->next = new_value;
                }
                current = new_value; // Move to the new value
            }
        }
    }
    return head;
}

// Function to print parsed JSON
void print_json(JSONValue *head) {
    JSONValue *current = head;
    while (current) {
        printf("Key: %s, Value: %s\n", current->key, current->value);
        current = current->next;
    }
}

// Function to free parsed JSON data
void free_json(JSONValue *head) {
    JSONValue *current = head;
    while (current) {
        JSONValue *next = current->next;
        free(current->key);
        free(current->value);
        free(current);
        current = next;
    }
}

int main() {
    const char *json_input = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";

    printf("Original JSON:\n%s\n\n", json_input);

    JSONValue *parsed_json = parse_json(json_input);
    
    printf("Parsed JSON:\n");
    print_json(parsed_json);

    // Cleanup
    free_json(parsed_json);

    return 0;
}