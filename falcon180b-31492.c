//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char* name;
    char* value;
} Metadata;

int parse_metadata(char* line, Metadata* metadata) {
    char* name_start = strstr(line, ": ");
    if (name_start == NULL) {
        return -1;
    }
    *name_start = '\0';
    metadata->name = strdup(line);
    metadata->value = strdup(name_start + 2);
    return 0;
}

void print_metadata(Metadata* metadata) {
    printf("Name: %s\nValue: %s\n", metadata->name, metadata->value);
}

void free_metadata(Metadata* metadata) {
    free(metadata->name);
    free(metadata->value);
}

int main(int argc, char** argv) {
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    Metadata metadata;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (parse_metadata(line, &metadata) == 0) {
            print_metadata(&metadata);
        }
    }

    fclose(file);
    free_metadata(&metadata);
    return 0;
}