//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_TAGS 10

typedef struct {
    char *name;
    char *value;
} tag_t;

typedef struct {
    char *filename;
    int num_tags;
    tag_t tags[MAX_NUM_TAGS];
} file_metadata_t;

int parse_line(char *line, tag_t *tag) {
    char *name = strtok(line, ":");
    char *value = strtok(NULL, ":");

    if (name == NULL || value == NULL) {
        return 0;
    }

    tag->name = strdup(name);
    tag->value = strdup(value);

    return 1;
}

int add_tag(file_metadata_t *metadata, tag_t tag) {
    if (metadata->num_tags >= MAX_NUM_TAGS) {
        return 0;
    }

    metadata->tags[metadata->num_tags++] = tag;

    return 1;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file_metadata_t metadata;
    metadata.filename = argv[1];
    metadata.num_tags = 0;

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *comment = strchr(line, '#');
        if (comment == NULL) {
            continue;
        }

        *comment = '\0';
        comment++;

        tag_t tag;
        if (parse_line(comment, &tag)) {
            add_tag(&metadata, tag);
        }
    }

    fclose(file);

    printf("Filename: %s\n", metadata.filename);
    printf("Number of tags: %d\n", metadata.num_tags);

    for (int i = 0; i < metadata.num_tags; i++) {
        printf("Tag %d:\n", i+1);
        printf("  Name: %s\n", metadata.tags[i].name);
        printf("  Value: %s\n", metadata.tags[i].value);
        printf("\n");
    }

    return 0;
}