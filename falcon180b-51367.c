//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_NUM_TAGS 10
#define TAG_SIZE 32

typedef struct {
    char name[TAG_SIZE];
    char value[MAX_LINE_SIZE];
} tag_t;

typedef struct {
    tag_t tags[MAX_NUM_TAGS];
    int num_tags;
} metadata_t;

void init_metadata(metadata_t *metadata) {
    metadata->num_tags = 0;
}

void add_tag(metadata_t *metadata, const char *name, const char *value) {
    if (metadata->num_tags >= MAX_NUM_TAGS) {
        printf("Error: Maximum number of tags reached.\n");
        return;
    }

    strncpy(metadata->tags[metadata->num_tags].name, name, TAG_SIZE);
    strncpy(metadata->tags[metadata->num_tags].value, value, MAX_LINE_SIZE);

    metadata->num_tags++;
}

void print_metadata(metadata_t *metadata) {
    for (int i = 0; i < metadata->num_tags; i++) {
        printf("%s: %s\n", metadata->tags[i].name, metadata->tags[i].value);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    metadata_t metadata;
    init_metadata(&metadata);

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *name = strtok(line, ":");
        char *value = strtok(NULL, ":");

        if (name == NULL || value == NULL) {
            printf("Error: Invalid metadata format.\n");
            fclose(file);
            return 1;
        }

        add_tag(&metadata, name, value);
    }

    fclose(file);
    print_metadata(&metadata);

    return 0;
}