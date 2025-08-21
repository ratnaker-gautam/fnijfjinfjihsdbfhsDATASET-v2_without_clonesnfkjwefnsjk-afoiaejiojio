//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    char *key;
    char *value;
    struct JsonValue *next;
} JsonValue;

// Function to create a new JSON value node
JsonValue* create_json_value(const char *key, const char *value) {
    JsonValue *newValue = (JsonValue*)malloc(sizeof(JsonValue));
    if (!newValue) return NULL;

    newValue->key = strdup(key);
    newValue->value = strdup(value);
    newValue->next = NULL;
    return newValue;
}

// Function to clean up the JSON value list
void free_json_value_list(JsonValue *head) {
    JsonValue *tmp;
    while (head) {
        tmp = head;
        head = head->next;

        free(tmp->key);
        free(tmp->value);
        free(tmp);
    }
}

// Function to trim whitespaces
char* trim_whitespace(char *str) {
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0)  return str;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end+1) = 0;
    return str;
}

// Function to parse a JSON string into a linked list of key-value pairs
JsonValue* parse_json(const char *json) {
    JsonValue *head = NULL;
    JsonValue *tail = NULL;

    const char *key_start = NULL;
    const char *value_start = NULL;
    char key[256];
    char value[256];
    int in_string = 0;

    for (const char *ptr = json; *ptr != '\0'; ptr++) {
        if (*ptr == '\"') {
            in_string = !in_string;
            if (!in_string && key_start && value_start) {
                strncpy(key, key_start, ptr - key_start);
                key[ptr - key_start] = '\0'; // Null terminate
                key_start = NULL;

                // Ignore spaces after the colon
                while (*(++ptr) == ' ' || *ptr == ':');

                value_start = ptr; // Start of value
            } else if (in_string && key_start == NULL) {
                key_start = ptr + 1; // Start of the key
            } else if (!in_string && value_start) {
                strncpy(value, value_start, ptr - value_start);
                value[ptr - value_start] = '\0'; // Null terminate

                // Create new JSON value node
                JsonValue *newValue = create_json_value(trim_whitespace(key), trim_whitespace(value));

                // Add it to the linked list
                if (tail) {
                    tail->next = newValue;
                } else {
                    head = newValue;
                }
                tail = newValue;
                value_start = NULL; // Reset value start for next pair
            }
        }
    }

    return head;
}

// Function to print the JSON values in linked list
void print_json(JsonValue *head) {
    printf("{\n");
    while (head) {
        printf("  \"%s\": \"%s\"", head->key, head->value);
        head = head->next;
        if (head) {
            printf(",\n");
        }
    }
    printf("\n}\n");
}

int main() {
    const char *json_input = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";
    JsonValue *parsed_json = parse_json(json_input);

    if (parsed_json) {
        print_json(parsed_json);
        free_json_value_list(parsed_json);
    } else {
        printf("Failed to parse JSON.\n");
    }

    return 0;
}