//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define MAX_METADATA_LENGTH 1024

struct metadata_entry {
    char *key;
    char *value;
};

struct metadata_list {
    struct metadata_entry *entries;
    size_t num_entries;
};

struct metadata_extractor {
    FILE *file;
    struct metadata_list *metadata;
};

struct metadata_extractor *metadata_extractor_new(FILE *file) {
    struct metadata_extractor *extractor = malloc(sizeof(struct metadata_extractor));
    extractor->file = file;
    extractor->metadata = malloc(sizeof(struct metadata_list));
    extractor->metadata->entries = NULL;
    extractor->metadata->num_entries = 0;
    return extractor;
}

void metadata_extractor_free(struct metadata_extractor *extractor) {
    for (size_t i = 0; i < extractor->metadata->num_entries; i++) {
        free(extractor->metadata->entries[i].key);
        free(extractor->metadata->entries[i].value);
    }
    free(extractor->metadata->entries);
    free(extractor->metadata);
    free(extractor);
}

int metadata_extractor_parse_line(struct metadata_extractor *extractor, char *line) {
    char *key, *value;

    key = strtok(line, ":");
    if (key == NULL) {
        return -1;
    }

    value = strtok(NULL, "\n");
    if (value == NULL) {
        return -1;
    }

    struct metadata_entry entry = {
        .key = strdup(key),
        .value = strdup(value)
    };

    extractor->metadata->entries = realloc(extractor->metadata->entries, (extractor->metadata->num_entries + 1) * sizeof(struct metadata_entry));
    extractor->metadata->entries[extractor->metadata->num_entries++] = entry;

    return 0;
}

int metadata_extractor_parse(struct metadata_extractor *extractor) {
    char line[MAX_METADATA_LENGTH];

    while (fgets(line, MAX_METADATA_LENGTH, extractor->file) != NULL) {
        metadata_extractor_parse_line(extractor, line);
    }

    return 0;
}

void metadata_extractor_print(struct metadata_extractor *extractor) {
    for (size_t i = 0; i < extractor->metadata->num_entries; i++) {
        printf("%s: %s\n", extractor->metadata->entries[i].key, extractor->metadata->entries[i].value);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    struct metadata_extractor *extractor = metadata_extractor_new(file);
    metadata_extractor_parse(extractor);
    metadata_extractor_print(extractor);
    metadata_extractor_free(extractor);

    fclose(file);
    return 0;
}