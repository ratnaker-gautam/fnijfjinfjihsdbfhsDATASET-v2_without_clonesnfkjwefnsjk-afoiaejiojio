//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct JsonValue {
    char *key;
    char *value;
    struct JsonValue *next;
} JsonValue;

typedef struct JsonObject {
    JsonValue *head;
} JsonObject;

// Function to create a new JsonValue
JsonValue* create_json_value(const char *key, const char *value) {
    JsonValue *new_value = (JsonValue *)malloc(sizeof(JsonValue));
    if (!new_value) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    new_value->key = strdup(key);
    new_value->value = strdup(value);
    new_value->next = NULL;
    return new_value;
}

// Function to create a new JsonObject
JsonObject* create_json_object() {
    JsonObject *obj = (JsonObject *)malloc(sizeof(JsonObject));
    if (!obj) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    obj->head = NULL;
    return obj;
}

// Function to add a key-value pair to a JsonObject
void add_key_value_to_json(JsonObject *obj, const char *key, const char *value) {
    JsonValue *new_value = create_json_value(key, value);
    new_value->next = obj->head;
    obj->head = new_value;
}

// Function to parse a JSON string into a JsonObject
JsonObject* parse_json(const char *json_string) {
    JsonObject *json_object = create_json_object();
    const char *ptr = json_string;

    while (*ptr) {
        // Skip whitespace
        while (*ptr == ' ' || *ptr == '\n' || *ptr == '\t') {
            ptr++;
        }

        // Check for null or empty
        if (*ptr == '\0') {
            break;
        }

        // Read key
        if (*ptr == '\"') {
            ptr++; // skip starting quote
            const char *key_start = ptr;
            while (*ptr != '\"') ptr++;
            size_t key_length = ptr - key_start;
            char *key = (char *)malloc(key_length + 1);
            strncpy(key, key_start, key_length);
            key[key_length] = '\0';
            ptr++; // skip ending quote

            // Skip whitespace
            while (*ptr == ' ' || *ptr == ':' || *ptr == '\n' || *ptr == '\t') ptr++;

            // Read value
            if (*ptr == '\"') {
                ptr++; // skip starting quote
                const char *value_start = ptr;
                while (*ptr != '\"') ptr++;
                size_t value_length = ptr - value_start;
                char *value = (char *)malloc(value_length + 1);
                strncpy(value, value_start, value_length);
                value[value_length] = '\0';
                ptr++; // skip ending quote

                add_key_value_to_json(json_object, key, value);
                free(key);
                free(value);
            }
        }
    }

    return json_object;
}

// Function to print the JsonObject
void print_json_object(JsonObject *json_object) {
    JsonValue *current = json_object->head;
    printf("{\n");
    while (current) {
        printf("\t\"%s\": \"%s\",\n", current->key, current->value);
        current = current->next;
    }
    printf("}\n");
}

// Function to free the JsonObject
void free_json_object(JsonObject *json_object) {
    JsonValue *current = json_object->head;
    while (current) {
        JsonValue *temp = current;
        current = current->next;
        free(temp->key);
        free(temp->value);
        free(temp);
    }
    free(json_object);
}

int main() {
    const char *json_string = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";

    JsonObject *json_object = parse_json(json_string);

    printf("Parsed JSON Object:\n");
    print_json_object(json_object);

    free_json_object(json_object);
    return 0;
}