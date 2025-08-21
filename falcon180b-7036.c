//Falcon-180B DATASET v1.0 Category: Building a JSON Parser ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct json_node {
    char *key;
    char *value;
    struct json_node *next;
} JSON_Node;

JSON_Node *create_node(char *key, char *value) {
    JSON_Node *new_node = (JSON_Node *) malloc(sizeof(JSON_Node));
    new_node->key = key;
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

void print_node(JSON_Node *node) {
    printf("Key: %s, Value: %s\n", node->key, node->value);
}

JSON_Node *parse_json(char *json_string) {
    char *key = NULL;
    char *value = NULL;
    JSON_Node *root = NULL;
    JSON_Node *current_node = NULL;
    char *token = strtok(json_string, "{");

    while (token!= NULL) {
        if (strcmp(token, "{") == 0) {
            current_node = create_node(key, value);
            root = root? root : current_node;
        } else if (strcmp(token, "}") == 0) {
            current_node = current_node->next;
        } else if (strcmp(token, ",") == 0) {
            key = value;
            value = NULL;
        } else if (strcmp(token, ":") == 0) {
            key = strtok(NULL, ":");
            value = strtok(NULL, ",");
        } else {
            printf("Invalid JSON format\n");
            exit(1);
        }
        token = strtok(NULL, "{");
    }

    return root;
}

int main() {
    char json_string[] = "{\"name\":\"Ada Lovelace\",\"age\":36,\"occupation\":\"Mathematician\"}";
    JSON_Node *root = parse_json(json_string);
    print_node(root);
    return 0;
}