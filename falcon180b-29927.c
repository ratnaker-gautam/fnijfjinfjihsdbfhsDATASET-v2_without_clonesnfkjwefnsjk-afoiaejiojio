//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

typedef struct {
    char filename[MAX_LINE_LENGTH];
    Metadata metadata;
} FileMetadata;

void print_metadata(Metadata *metadata) {
    printf("Key: %s\n", metadata->key);
    printf("Value: %s\n", metadata->value);
}

void print_file_metadata(FileMetadata *file_metadata) {
    printf("Filename: %s\n", file_metadata->filename);
    print_metadata(&file_metadata->metadata);
}

void extract_metadata(char *line, Metadata *metadata) {
    char *key = strtok(line, ":");
    char *value = strtok(NULL, ":");

    if (key == NULL || value == NULL) {
        return;
    }

    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char filename[MAX_LINE_LENGTH];
    Metadata metadata;
    FileMetadata file_metadata;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strstr(line, "Filename:") == line) {
            sscanf(line, "Filename: %s", filename);
            memset(&file_metadata, 0, sizeof(FileMetadata));
            strcpy(file_metadata.filename, filename);
        } else if (strstr(line, "Metadata:") == line) {
            extract_metadata(line, &metadata);
            file_metadata.metadata = metadata;
        }
    }

    print_file_metadata(&file_metadata);

    return 0;
}