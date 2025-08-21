//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} Metadata;

Metadata *metadata_array = NULL;
int metadata_count = 0;

void add_metadata(char *name, char *value) {
    if (metadata_array == NULL) {
        metadata_array = (Metadata *)malloc(sizeof(Metadata));
        metadata_count = 1;
    } else {
        metadata_array = (Metadata *)realloc(metadata_array, sizeof(Metadata) * ++metadata_count);
    }

    metadata_array[metadata_count - 1].name = strdup(name);
    metadata_array[metadata_count - 1].value = strdup(value);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *name, *value;
    FILE *file;

    file = fopen("metadata.txt", "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        name = strtok(line, ":");
        value = strtok(NULL, ":");

        if (name!= NULL && value!= NULL) {
            add_metadata(name, value);
        }
    }

    fclose(file);

    printf("Metadata:\n");
    for (int i = 0; i < metadata_count; i++) {
        printf("%s: %s\n", metadata_array[i].name, metadata_array[i].value);
    }

    return 0;
}