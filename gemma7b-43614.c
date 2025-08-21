//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

typedef struct MetadataEntry {
    char *key;
    char *value;
} MetadataEntry;

MetadataEntry *extractMetadata(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char buffer[MAX_BUFFER_SIZE];
    size_t read_size = read(fp, buffer, MAX_BUFFER_SIZE);

    fclose(fp);

    char *metadata_start = strstr(buffer, "Metadata:");
    if (metadata_start == NULL) {
        return NULL;
    }

    char *key_start = strstr(metadata_start, "Key:");
    char *value_start = strstr(key_start, "Value:");

    MetadataEntry *entries = malloc(sizeof(MetadataEntry) * 10);
    int i = 0;
    while (key_start && value_start) {
        entries[i].key = strdup(key_start + 5);
        entries[i].value = strdup(value_start + 6);
        i++;
        key_start = strstr(value_start, "Key:");
        value_start = strstr(key_start, "Value:");
    }

    return entries;
}

int main() {
    char *filename = "test.txt";
    MetadataEntry *entries = extractMetadata(filename);

    if (entries) {
        for (int i = 0; entries[i].key; i++) {
            printf("%s: %s\n", entries[i].key, entries[i].value);
        }
    }

    return 0;
}