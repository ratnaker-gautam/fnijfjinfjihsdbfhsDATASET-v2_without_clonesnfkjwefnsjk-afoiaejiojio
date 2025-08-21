//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

typedef struct {
    char *name;
    char *value;
} MetadataEntry;

typedef struct {
    int num_entries;
    MetadataEntry *entries;
} Metadata;

Metadata *extract_metadata(const char *data, size_t size) {
    Metadata *metadata = malloc(sizeof(Metadata));
    if (!metadata) {
        return NULL;
    }

    metadata->num_entries = 0;
    metadata->entries = NULL;

    char *start = data;
    char *end = data + size;

    while (start < end) {
        char *line_end = strchr(start, '\n');
        if (!line_end) {
            break;
        }

        char *colon = strchr(start, ':');
        if (!colon) {
            start = line_end + 1;
            continue;
        }

        *colon = '\0';

        MetadataEntry *entry = malloc(sizeof(MetadataEntry));
        if (!entry) {
            free(metadata);
            return NULL;
        }

        entry->name = strdup(start);
        entry->value = strdup(colon + 1);

        if (!entry->name || !entry->value) {
            free(entry);
            free(metadata);
            return NULL;
        }

        metadata->entries = realloc(metadata->entries, (metadata->num_entries + 1) * sizeof(MetadataEntry));
        if (!metadata->entries) {
            free(entry);
            free(metadata);
            return NULL;
        }

        metadata->entries[metadata->num_entries++] = *entry;

        start = line_end + 1;
    }

    return metadata;
}

void free_metadata(Metadata *metadata) {
    if (!metadata) {
        return;
    }

    for (int i = 0; i < metadata->num_entries; i++) {
        free(metadata->entries[i].name);
        free(metadata->entries[i].value);
    }

    free(metadata->entries);
    free(metadata);
}

int main() {
    const char *data = "name: John Doe\nage: 30\noccupation: software engineer";
    size_t size = strlen(data);

    Metadata *metadata = extract_metadata(data, size);
    if (!metadata) {
        fprintf(stderr, "Failed to extract metadata\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < metadata->num_entries; i++) {
        printf("%s: %s\n", metadata->entries[i].name, metadata->entries[i].value);
    }

    free_metadata(metadata);

    return EXIT_SUCCESS;
}