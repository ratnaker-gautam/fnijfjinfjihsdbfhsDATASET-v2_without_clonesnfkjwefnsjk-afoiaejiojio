//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    int line_number;
    char *value;
} metadata_t;

int compare_metadata(const void *a, const void *b) {
    metadata_t *meta_a = (metadata_t *)a;
    metadata_t *meta_b = (metadata_t *)b;

    if (meta_a->line_number < meta_b->line_number) {
        return -1;
    } else if (meta_a->line_number > meta_b->line_number) {
        return 1;
    } else {
        return 0;
    }
}

void print_metadata(metadata_t *metadata, int count) {
    qsort(metadata, count, sizeof(metadata_t), compare_metadata);

    for (int i = 0; i < count; i++) {
        printf("Line %d: %s = %s\n", metadata[i].line_number, metadata[i].name, metadata[i].value);
    }
}

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *name, *value;
    metadata_t metadata[100];
    int count = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        name = strtok(line, ": ");
        value = strtok(NULL, ":");

        if (name!= NULL && value!= NULL) {
            metadata[count].name = strdup(name);
            metadata[count].value = strdup(value);
            metadata[count++].line_number = count;
        }
    }

    fclose(file);
    print_metadata(metadata, count);

    for (int i = 0; i < count; i++) {
        free(metadata[i].name);
        free(metadata[i].value);
    }

    return 0;
}