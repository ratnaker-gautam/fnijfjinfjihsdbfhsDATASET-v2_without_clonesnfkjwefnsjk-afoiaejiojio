//Gemma-7B DATASET v1.0 Category: Building a JSON Parser ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct JsonNode {
    char type;
    union {
        struct JsonNode* array_node;
        struct JsonNode* object_node;
        char* string_node;
        int number_node;
    } data;
} JsonNode;

int main() {
    char json_string[] = "{ 'name': 'John Doe', 'age': 30, 'interests': ['music', 'reading', 'coding'] }";
    int json_length = strlen(json_string);
    JsonNode* root = malloc(sizeof(JsonNode));

    root->type = 'o';
    root->data.object_node = malloc(sizeof(struct JsonNode) * json_length);

    // Invade the JSON string and build the tree recursively
    parse_json(json_string, root, 0);

    // Print the parsed JSON tree
    print_json(root);

    free(root);
    return 0;
}

void parse_json(char* json_string, JsonNode* node, int index) {
    char current_char = json_string[index];

    // Handle different JSON data types
    switch (current_char) {
        case '"':
            node->type = 's';
            node->data.string_node = strdup(json_string + index + 1);
            break;
        case 'n':
            node->type = 'n';
            node->data.number_node = atoi(json_string + index + 1);
            break;
        case '[':
            node->type = 'a';
            node->data.array_node = malloc(sizeof(struct JsonNode) * 10);
            parse_json(json_string, node->data.array_node, index + 1);
            break;
        case '{':
            node->type = 'o';
            node->data.object_node = malloc(sizeof(struct JsonNode) * 10);
            parse_json(json_string, node->data.object_node, index + 1);
            break;
    }

    // Move to the next character in the JSON string
    index++;

    // Recursively parse the remaining JSON data
    parse_json(json_string, node, index);
}

void print_json(JsonNode* node) {
    switch (node->type) {
        case 'o':
            printf("{");
            print_json(node->data.object_node);
            printf("}");
            break;
        case 'a':
            printf("[");
            print_json(node->data.array_node);
            printf("]");
            break;
        case 's':
            printf("\"%s\"", node->data.string_node);
            break;
        case 'n':
            printf("%d", node->data.number_node);
            break;
    }

    printf(", ");
}