//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TAG_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char tag[MAX_TAG_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void addMetadata(Metadata *metadata, char *tag, char *value) {
    strncpy(metadata->tag, tag, MAX_TAG_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    FILE *metadataFile = fopen(argv[1], "r");
    if (metadataFile == NULL) {
        printf("Error: could not open metadata file.\n");
        return 1;
    }

    Metadata metadata = {0};
    char line[MAX_LINE_LENGTH] = {0};

    while (fgets(line, MAX_LINE_LENGTH, metadataFile)!= NULL) {
        char *tag = strtok(line, ":");
        char *value = strtok(NULL, ":");
        if (tag!= NULL && value!= NULL) {
            tag[strcspn(tag, " ")] = '\0';
            value[strcspn(value, " ")] = '\0';
            addMetadata(&metadata, tag, value);
        }
    }

    fclose(metadataFile);

    printf("Metadata:\n");
    printf("---------\n");
    printf("Tag: %s\n", metadata.tag);
    printf("Value: %s\n", metadata.value);

    return 0;
}