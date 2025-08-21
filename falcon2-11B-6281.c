//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct json_node {
    char *key;
    char *value;
    struct json_node *next;
} json_node;

json_node *create_json_node(char *key, char *value) {
    json_node *new_node = (json_node *)malloc(sizeof(json_node));
    new_node->key = key;
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

void free_json_node(json_node *node) {
    if (node == NULL) {
        return;
    }
    free_json_node(node->next);
    free(node);
}

void print_json_node(json_node *node) {
    if (node == NULL) {
        return;
    }
    printf("(%s, %s)\n", node->key, node->value);
    print_json_node(node->next);
}

void parse_json(json_node *root, char *json_str) {
    char *ptr = strtok(json_str, ",");
    while (ptr!= NULL) {
        json_node *new_node = create_json_node(ptr, NULL);
        new_node->next = root;
        root = new_node;
        ptr = strtok(NULL, ",");
    }
}

int main() {
    char json_str[] = "\"name\": \"John\", \"age\": 30, \"city\": \"New York\"";
    json_node *root = NULL;
    parse_json(root, json_str);
    print_json_node(root);
    free_json_node(root);
    return 0;
}