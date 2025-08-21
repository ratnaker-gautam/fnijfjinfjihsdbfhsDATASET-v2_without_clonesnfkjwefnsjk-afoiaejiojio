//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    int line_number = 0;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;

    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;
        if (strstr(line, "author:")!= NULL) {
            metadata.name = "author";
            metadata.value = strtok(line, ":");
        } else if (strstr(line, "title:")!= NULL) {
            metadata.name = "title";
            metadata.value = strtok(line, ":");
        } else if (strstr(line, "date:")!= NULL) {
            metadata.name = "date";
            metadata.value = strtok(line, ":");
        }
    }

    printf("Metadata:\n");
    if (metadata.name!= NULL) {
        printf(" %s: %s\n", metadata.name, metadata.value);
    } else {
        printf(" No metadata found.\n");
    }

    fclose(file);
    exit(0);
}