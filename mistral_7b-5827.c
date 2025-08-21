//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma once

typedef struct _Metadata {
    char name[256];
    int value;
} Metadata;

typedef struct _Tag {
    char name[256];
    Metadata metadata;
    struct _Tag *next;
} Tag;

void print_tag(Tag *tag) {
    printf("%s: %s = %d\n", tag->name, tag->metadata.name, tag->metadata.value);
}

Tag *parse_metadata(const char *buffer, size_t size) {
    Tag *current = NULL, *next = NULL;
    size_t current_position = 0;

    while (current_position < size) {
        next = malloc(sizeof(Tag));
        if (!next) {
            fprintf(stderr, "Out of memory\n");
            while (current) {
                Tag *temp = current;
                current = current->next;
                free(temp);
            }
            exit(EXIT_FAILURE);
        }

        strncpy(next->name, buffer + current_position, sizeof(next->name) - 1);
        next->name[sizeof(next->name) - 1] = '\0';
        current_position += strlen(next->name) + 1;

        if (strstr(buffer + current_position, ":") || current_position + 5 >= size) {
            free(next);
            continue;
        }

        sscanf(buffer + current_position, "%d", &(next->metadata.value));
        current_position += strlen(next->metadata.name) + strlen(":") + 1 + sizeof(int);

        next->next = current;
        current = next;
    }

    return current;
}

int main() {
    const char metadata_buffer[] =
        "Tag1:Name1:5\n"
        "Tag2:Name2:10\n"
        "Tag3:Name3:15";

    Tag *tags = parse_metadata(metadata_buffer, sizeof(metadata_buffer) - 1);

    for (Tag *tag = tags; tag; tag = tag->next) {
        print_tag(tag);
    }

    while (tags) {
        Tag *temp = tags;
        tags = tags->next;
        free(temp);
    }

    return EXIT_SUCCESS;
}