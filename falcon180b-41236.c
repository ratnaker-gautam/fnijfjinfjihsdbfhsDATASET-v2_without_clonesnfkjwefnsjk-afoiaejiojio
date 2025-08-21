//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_METADATA_NAME_SIZE 64
#define MAX_METADATA_VALUE_SIZE 256

typedef struct {
    char name[MAX_METADATA_NAME_SIZE];
    char value[MAX_METADATA_VALUE_SIZE];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    int lineNumber = 0;
    int metadataCount = 0;
    Metadata metadata[10]; // assume max 10 metadata

    if (argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        lineNumber++;
        char *metadataName = strstr(line, "Metadata:");
        if (metadataName!= NULL) {
            metadataName += strlen("Metadata:");
            char *metadataValue = strchr(metadataName, ':');
            if (metadataValue!= NULL) {
                *metadataValue = '\0';
                metadataValue++;
                strncpy(metadata[metadataCount].name, metadataName, MAX_METADATA_NAME_SIZE - 1);
                strncpy(metadata[metadataCount].value, metadataValue, MAX_METADATA_VALUE_SIZE - 1);
                metadataCount++;
            }
        }
    }

    fclose(file);

    printf("File: %s\n", argv[1]);
    printf("Line number: %d\n", lineNumber);
    printf("Metadata count: %d\n", metadataCount);

    for (int i = 0; i < metadataCount; i++) {
        printf("Metadata %d:\n", i + 1);
        printf("Name: %s\n", metadata[i].name);
        printf("Value: %s\n", metadata[i].value);
        printf("\n");
    }

    return 0;
}