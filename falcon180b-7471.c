//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 1000
#define MAX_LINE_LENGTH 10000

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char *p;
    int linenum = 0;
    metadata_t metadata = { NULL, NULL };

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        linenum++;

        // Check for metadata
        p = strstr(line, "Metadata:");
        if (p!= NULL) {
            // Extract name and value
            char *name = strtok(p, " ");
            char *value = strtok(NULL, " ");

            // Allocate memory for name and value strings
            metadata.name = malloc(strlen(name) + 1);
            metadata.value = malloc(strlen(value) + 1);

            // Copy name and value strings
            strcpy(metadata.name, name);
            strcpy(metadata.value, value);
        }
    }

    fclose(file);

    // Print metadata
    if (metadata.name!= NULL && metadata.value!= NULL) {
        printf("Filename: %s\n", filename);
        printf("Line number: %d\n", linenum);
        printf("Metadata:\n");
        printf("Name: %s\n", metadata.name);
        printf("Value: %s\n", metadata.value);
    } else {
        fprintf(stderr, "No metadata found in file.\n");
    }

    free(metadata.name);
    free(metadata.value);
    return 0;
}