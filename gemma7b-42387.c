//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char *key;
    char *value;
    struct JsonNode *next;
} JsonNode;

int main() {
    char json_string[] = "{ 'name': 'John Doe', 'age': 30 }";
    int json_string_length = strlen(json_string);

    JsonNode *root = malloc(sizeof(JsonNode));
    root->key = NULL;
    root->value = NULL;
    root->next = NULL;

    // Parse the JSON string
    char *current_position = json_string;
    while (current_position < json_string + json_string_length) {
        // Identify the key-value pair
        char *key = NULL;
        char *value = NULL;
        int key_length = 0;
        for (int i = 0; current_position[i] != ':'; i++) {
            key = malloc(key_length + 1);
            key_length++;
            key[i] = current_position[i];
        }
        key[key_length] = '\0';

        // Identify the value
        current_position++;
        char *value_start = current_position;
        int value_length = 0;
        for (int i = 0; current_position[i] != '}'; i++) {
            value = malloc(value_length + 1);
            value_length++;
            value[i] = current_position[i];
        }
        value[value_length] = '\0';

        // Create a new JSON node
        JsonNode *node = malloc(sizeof(JsonNode));
        node->key = key;
        node->value = value;
        node->next = root->next;
        root->next = node;
    }

    // Print the JSON data
    for (JsonNode *node = root->next; node; node = node->next) {
        printf("%s: %s\n", node->key, node->value);
    }

    free(root);

    return 0;
}