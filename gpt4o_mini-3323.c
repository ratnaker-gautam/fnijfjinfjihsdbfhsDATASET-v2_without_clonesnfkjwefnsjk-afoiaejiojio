//GPT-4o-mini DATASET v1.0 Category: Building a JSON Parser ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_JSON_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 256

typedef struct JsonNode {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    struct JsonNode *next;
} JsonNode;

JsonNode* create_node(const char *key, const char *value) {
    JsonNode *new_node = (JsonNode*)malloc(sizeof(JsonNode));
    if (new_node) {
        strncpy(new_node->key, key, MAX_KEY_SIZE);
        strncpy(new_node->value, value, MAX_VALUE_SIZE);
        new_node->next = NULL;
    }
    return new_node;
}

void append_node(JsonNode **head, const char *key, const char *value) {
    JsonNode *new_node = create_node(key, value);
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    
    JsonNode *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
}

void free_list(JsonNode *head) {
    JsonNode *temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void parse_json(const char *json, JsonNode **head) {
    const char *p = json;
    
    while (*p) {
        while (isspace(*p)) p++; // Skip whitespace

        if (*p == '{' || *p == '}') {
            p++; // Ignore curly brackets
            continue;
        }

        char key[MAX_KEY_SIZE], value[MAX_VALUE_SIZE];
        memset(key, 0, sizeof(key));
        memset(value, 0, sizeof(value));

        // Parse key
        if (*p == '\"') {
            p++;
            char *key_ptr = key;
            while (*p && *p != '\"') {
                *key_ptr++ = *p++;
            }
            *key_ptr = '\0';  // Null terminate the key
            p++; // Skip closing quote
        }

        while (isspace(*p)) p++; // Skip whitespace
        
        // Expecting a colon
        if (*p == ':') {
            p++; // Skip colon
        }

        while (isspace(*p)) p++; // Skip whitespace

        // Parse value
        if (*p == '\"') {
            p++;
            char *value_ptr = value;
            while (*p && *p != '\"') {
                *value_ptr++ = *p++;
            }
            *value_ptr = '\0';  // Null terminate the value
            p++; // Skip closing quote
            
            // Append to linked list
            append_node(head, key, value);
        }

        while (isspace(*p)) p++; // Skip whitespace
    }
}

void print_json_list(JsonNode *head) {
    JsonNode *temp = head;
    while (temp != NULL) {
        printf("Key: %s, Value: %s\n", temp->key, temp->value);
        temp = temp->next;
    }
}

int main() {
    const char json_string[MAX_JSON_SIZE] = "{\"name\":\"John Doe\", \"age\":\"30\", \"city\":\"New York\"}";
    JsonNode *json_list = NULL;

    parse_json(json_string, &json_list);
    print_json_list(json_list);

    free_list(json_list);
    return 0;
}