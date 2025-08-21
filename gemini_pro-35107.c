//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

#define BUF_SIZE 1024

struct Metadata {
    char *key;
    char *value;
};

struct MetadataNode {
    struct Metadata metadata;
    struct MetadataNode *next;
};

struct MetadataList {
    struct MetadataNode *head;
    struct MetadataNode *tail;
    int size;
};

struct MetadataList *create_list() {
    struct MetadataList *list = malloc(sizeof(struct MetadataList));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

void destroy_list(struct MetadataList *list) {
    struct MetadataNode *current = list->head;
    while (current != NULL) {
        struct MetadataNode *next = current->next;
        free(current->metadata.key);
        free(current->metadata.value);
        free(current);
        current = next;
    }
    free(list);
}

bool add_metadata(struct MetadataList *list, char *key, char *value) {
    struct MetadataNode *new_node = malloc(sizeof(struct MetadataNode));
    if (new_node == NULL) {
        return false;
    }
    new_node->metadata.key = strdup(key);
    new_node->metadata.value = strdup(value);
    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
    list->size++;
    return true;
}

char *get_metadata(struct MetadataList *list, char *key) {
    struct MetadataNode *current = list->head;
    while (current != NULL) {
        if (strcmp(current->metadata.key, key) == 0) {
            return current->metadata.value;
        }
        current = current->next;
    }
    return NULL;
}

void print_metadata(struct MetadataList *list) {
    struct MetadataNode *current = list->head;
    while (current != NULL) {
        printf("%s: %s\n", current->metadata.key, current->metadata.value);
        current = current->next;
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    struct MetadataList *metadata = create_list();
    char buffer[BUF_SIZE];
    while (fgets(buffer, BUF_SIZE, file) != NULL) {
        char *key = strtok(buffer, ":");
        if (key == NULL) {
            continue;
        }
        char *value = strtok(NULL, "\n");
        if (value == NULL) {
            continue;
        }
        add_metadata(metadata, key, value);
    }

    fclose(file);

    print_metadata(metadata);
    destroy_list(metadata);

    return EXIT_SUCCESS;
}