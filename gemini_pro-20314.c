//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct {
    char *name;
    char *value;
} Metadatum;

typedef struct {
    char *name;
    Metadatum **metadata;
    int metadata_count;
} Object;

Metadatum *create_metadatum(char *name, char *value) {
    Metadatum *metadatum = malloc(sizeof(Metadatum));
    metadatum->name = strdup(name);
    metadatum->value = strdup(value);
    return metadatum;
}

Object *create_object(char *name) {
    Object *object = malloc(sizeof(Object));
    object->name = strdup(name);
    object->metadata = NULL;
    object->metadata_count = 0;
    return object;
}

void add_metadatum(Object *object, Metadatum *metadatum) {
    object->metadata = realloc(object->metadata, (object->metadata_count + 1) * sizeof(Metadatum *));
    object->metadata[object->metadata_count++] = metadatum;
}

void print_object(Object *object) {
    printf("Object: %s\n", object->name);
    for (int i = 0; i < object->metadata_count; i++) {
        printf("  %s: %s\n", object->metadata[i]->name, object->metadata[i]->value);
    }
}

void free_object(Object *object) {
    free(object->name);
    for (int i = 0; i < object->metadata_count; i++) {
        free(object->metadata[i]->name);
        free(object->metadata[i]->value);
        free(object->metadata[i]);
    }
    free(object->metadata);
    free(object);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, ":");
        char *value = strtok(NULL, "\n");
        if (name && value) {
            Object *object = create_object(name);
            Metadatum *metadatum = create_metadatum(name, value);
            add_metadatum(object, metadatum);
            print_object(object);
            free_object(object);
        }
    }

    fclose(file);
    return 0;
}