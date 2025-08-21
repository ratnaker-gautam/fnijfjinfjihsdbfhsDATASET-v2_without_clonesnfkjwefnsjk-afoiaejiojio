//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000

typedef struct {
    char *name;
    char *value;
} metadata_t;

void add_metadata(metadata_t *metadata, int count, char *name, char *value) {
    if (count >= MAX_TOKENS) {
        printf("Error: Too many metadata tokens.\n");
        exit(1);
    }
    metadata[count].name = strdup(name);
    metadata[count].value = strdup(value);
    count++;
}

void print_metadata(metadata_t *metadata, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %s\n", metadata[i].name, metadata[i].value);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[1024];
    int line_number = 1;
    int metadata_count = 0;
    metadata_t metadata[MAX_TOKENS];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, "\r\n");
        while (token!= NULL) {
            if (strncmp(token, "//@", 3) == 0) {
                char *name_value = strtok(token + 3, " ");
                char *name = strtok(name_value, ":");
                char *value = strtok(NULL, ":");
                add_metadata(metadata, metadata_count, name, value);
            }
            token = strtok(NULL, "\r\n");
        }
        line_number++;
    }

    print_metadata(metadata, metadata_count);

    fclose(file);
    return 0;
}