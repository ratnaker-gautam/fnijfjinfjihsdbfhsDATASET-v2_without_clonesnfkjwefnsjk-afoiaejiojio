//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdarg.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char *key;
    char *value;
    struct metadata_item *next;
} metadata_item;

metadata_item *metadata_head = NULL;

void push_metadata(char *key, char *value) {
    metadata_item *new_item = (metadata_item *) malloc(sizeof(metadata_item));
    new_item->key = strdup(key);
    new_item->value = strdup(value);
    new_item->next = NULL;
    if (metadata_head == NULL) {
        metadata_head = new_item;
    } else {
        metadata_item *current = metadata_head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_item;
    }
}

void print_metadata() {
    metadata_item *current = metadata_head;
    while (current!= NULL) {
        printf("%s: %s\n", current->key, current->value);
        current = current->next;
    }
}

void free_metadata() {
    metadata_item *current = metadata_head;
    while (current!= NULL) {
        free(current->key);
        free(current->value);
        free(current);
        current = current->next;
    }
    metadata_head = NULL;
}

bool is_metadata_key(char *key) {
    if (strncmp(key, "title", strlen("title")) == 0) {
        return true;
    } else if (strncmp(key, "author", strlen("author")) == 0) {
        return true;
    } else if (strncmp(key, "date", strlen("date")) == 0) {
        return true;
    } else {
        return false;
    }
}

void extract_metadata(char *line) {
    char *key = NULL;
    char *value = NULL;
    char *token = strtok(line, ":");
    if (token!= NULL) {
        key = strdup(token);
        token = strtok(NULL, ":");
        if (token!= NULL) {
            value = strdup(token);
            push_metadata(key, value);
        }
    }
}

void extract_metadata_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        extract_metadata(line);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    extract_metadata_file(file);
    print_metadata();
    free_metadata();
    fclose(file);
    return 0;
}