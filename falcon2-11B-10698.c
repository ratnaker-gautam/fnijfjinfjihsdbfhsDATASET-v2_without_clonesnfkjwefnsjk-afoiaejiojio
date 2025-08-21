//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_SIZE 1000

typedef struct json_node {
    char* key;
    char* value;
    struct json_node* next;
} json_node;

json_node* parse_json(char* json_str) {
    json_node* root = NULL;
    json_node* current = NULL;
    int i = 0;
    int len = strlen(json_str);

    // Initialize root node
    root = malloc(sizeof(json_node));
    if (!root) {
        printf("Error: Out of memory.\n");
        exit(1);
    }
    root->next = NULL;

    // Split JSON string into key-value pairs
    char* token = strtok(json_str, ",");
    while (token!= NULL) {
        json_node* new_node = malloc(sizeof(json_node));
        if (!new_node) {
            printf("Error: Out of memory.\n");
            exit(1);
        }
        new_node->next = NULL;

        // Split key and value
        char* key_val_pair = strtok(token, ":");
        char* key = strtok(NULL, ":");
        char* value = strtok(NULL, ":");

        // Check for empty key or value
        if (key == NULL || value == NULL) {
            printf("Error: Invalid JSON format.\n");
            exit(1);
        }

        // Add node to the current node
        if (current == NULL) {
            root = new_node;
            current = new_node;
        } else {
            current->next = new_node;
            current = current->next;
        }

        // Free memory for key and value
        free(key_val_pair);
        free(key);
        free(value);

        // Get next token
        token = strtok(NULL, ",");
    }

    return root;
}

void print_json(json_node* root) {
    if (root == NULL) {
        return;
    }

    printf("{");
    json_node* current = root;
    while (current!= NULL) {
        printf("\"%s\":\"%s\"", current->key, current->value);
        current = current->next;
        if (current!= NULL) {
            printf(",");
        }
    }
    printf("}");
}

int main() {
    char json_str[] = "\"name\":\"John Doe\",\"age\":30,\"city\":\"New York\",";
    json_node* root = parse_json(json_str);
    if (root == NULL) {
        printf("Error: Failed to parse JSON.\n");
        return 1;
    }
    print_json(root);
    json_node* current = root;
    while (current!= NULL) {
        json_node* next = current->next;
        free(current->key);
        free(current->value);
        free(current);
        current = next;
    }
    free(root);
    return 0;
}