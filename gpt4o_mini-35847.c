//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct JsonValue {
    char *key;
    char *value;
    struct JsonValue *next;
} JsonValue;

JsonValue *parse_json(const char *json);
void free_json(JsonValue *head);
void trim_whitespace(char *str);
char *get_token(const char **json);
JsonValue *add_to_list(JsonValue *head, const char *key, const char *value);

int main() {
    const char *json_string = "{\"name\": \"John\", \"age\": \"30\", \"city\": \"New York\"}";
    
    JsonValue *json_data = parse_json(json_string);
    JsonValue *current = json_data;

    printf("Parsed JSON data:\n");
    while (current != NULL) {
        printf("Key: %s, Value: %s\n", current->key, current->value);
        current = current->next;
    }

    free_json(json_data);
    return 0;
}

JsonValue *parse_json(const char *json) {
    JsonValue *head = NULL;
    const char *ptr = json;

    while (*ptr) {
        char *key = get_token(&ptr);
        if (!key) break;

        ptr++; // Skip the colon

        char *value = get_token(&ptr);
        if (!value) {
            free(key);
            break;
        }

        head = add_to_list(head, key, value);
    }
    
    return head;
}

char *get_token(const char **json) {
    char buffer[256];
    int index = 0;
    
    while (**json && isspace(**json)) (*json)++; // Ignore whitespace

    if (**json == '\"') {
        (*json)++; // Skip opening quote
        while (**json != '\"' && **json != '\0' && index < sizeof(buffer) - 1) {
            buffer[index++] = **json;
            (*json)++;
        }
        buffer[index] = '\0';

        if (**json == '\"') (*json)++; // Skip closing quote
        return strdup(buffer); // Return a new string
    }

    return NULL; // Invalid token
}

JsonValue *add_to_list(JsonValue *head, const char *key, const char *value) {
    JsonValue *new_node = (JsonValue *)malloc(sizeof(JsonValue));
    new_node->key = key; 
    new_node->value = value;
    new_node->next = head;
    return new_node;
}

void free_json(JsonValue *head) {
    JsonValue *current = head;
    while (current != NULL) {
        JsonValue *next = current->next;
        free(current->key);
        free(current->value);
        free(current);
        current = next;
    }
}