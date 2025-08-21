//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    metadata_t metadata = {NULL, NULL};
    int in_metadata = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (in_metadata) {
            char *value_start = strchr(line, ':');
            if (value_start!= NULL) {
                *value_start = '\0';
                metadata.value = strdup(value_start + 1);
                in_metadata = 0;
            }
        } else {
            char *name_start = strchr(line, ':');
            if (name_start!= NULL) {
                *name_start = '\0';
                metadata.name = strdup(line);
                in_metadata = 1;
            }
        }
    }

    if (metadata.name!= NULL && metadata.value!= NULL) {
        printf("Name: %s\nValue: %s\n", metadata.name, metadata.value);
    } else {
        printf("No metadata found.\n");
    }

    fclose(fp);
    free(metadata.name);
    free(metadata.value);
    return 0;
}