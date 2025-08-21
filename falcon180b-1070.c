//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char *key;
    char *value;
    struct metadata_node *next;
} metadata_node_t;

metadata_node_t *metadata_root = NULL;

void add_metadata(char *key, char *value) {
    metadata_node_t *new_node = (metadata_node_t *)malloc(sizeof(metadata_node_t));
    new_node->key = strdup(key);
    new_node->value = strdup(value);
    new_node->next = metadata_root;
    metadata_root = new_node;
}

void print_metadata() {
    metadata_node_t *current_node = metadata_root;
    while (current_node!= NULL) {
        printf("%s: %s\n", current_node->key, current_node->value);
        current_node = current_node->next;
    }
}

void free_metadata() {
    metadata_node_t *current_node = metadata_root;
    while (current_node!= NULL) {
        metadata_node_t *next_node = current_node->next;
        free(current_node->key);
        free(current_node->value);
        free(current_node);
        current_node = next_node;
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    metadata_node_t *current_node = metadata_root;

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(key, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(value, token);
        add_metadata(key, value);
    }

    fclose(input_file);
    print_metadata();
    free_metadata();

    return 0;
}