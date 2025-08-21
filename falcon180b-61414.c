//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

void parse_line(char *line, metadata_t *metadata) {
    char *delimiter = "=";
    char *token = strtok(line, delimiter);

    if (token == NULL) {
        return;
    }

    metadata->name = strdup(token);

    token = strtok(NULL, delimiter);
    if (token == NULL) {
        metadata->value = strdup("");
    } else {
        metadata->value = strdup(token);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    metadata_t metadata;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_line(line, &metadata);
        printf("%s: %s\n", metadata.name, metadata.value);
    }

    fclose(file);
    return 0;
}