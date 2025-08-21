//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_DEPTH 50
#define MAX_KEY_LEN 50
#define MAX_VAL_LEN 200

typedef struct Node {
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
    struct Node* next;
    struct Node* child;
} Node;

Node* create_node(char* key, char* value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    strcpy(new_node->key, key);
    strcpy(new_node->value, value);
    new_node->next = NULL;
    new_node->child = NULL;
    return new_node;
}

Node* parse_resume(Node* root, char* line) {
    Node* current = root;
    char* token;
    char key[MAX_KEY_LEN], value[MAX_VAL_LEN];
    bool is_key = true;

    token = strtok(line, ":");
    while (token != NULL) {
        if (is_key) {
            strcpy(key, token);
            is_key = false;
            current->child = create_node(key, "");
            current = current->child;
        } else {
            strcpy(value, token);
            strcat(value, ":");
            strtok(value, ":");
            strcpy(current->value, value);
        }

        token = strtok(NULL, ":");
    }

    return current;
}

bool parse_file(Node* root, char* filename) {
    FILE* file = fopen(filename, "r");
    char line[1024];
    bool success = true;

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        success = false;
    } else {
        while (fgets(line, sizeof(line), file) != NULL) {
            if (strlen(line) > 0 && line[strlen(line) - 1] == '\n') {
                line[strlen(line) - 1] = '\0';
            }
            if (strlen(line) > 0) {
                parse_resume(root, line);
            }
        }

        fclose(file);
    }

    return success;
}

int main() {
    Node* root = create_node("", "");

    if (parse_file(root, "resume.txt")) {
        print_tree(root, 0);
    } else {
        printf("Error: Unable to parse resume file\n");
    }

    free(root);
    return 0;
}

void print_tree(Node* node, int depth) {
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    printf("%s: %s\n", node->key, node->value);

    if (node->child != NULL) {
        print_tree(node->child, depth + 1);
    }
}