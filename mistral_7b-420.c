//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_IDENTIFIER_LENGTH 64
#define MAX_NUM_IDENTIFIERS 128
#define MAX_NUM_METADATA_PAIRS 1024

typedef struct {
    char identifier[MAX_IDENTIFIER_LENGTH];
    char metadata[MAX_LINE_LENGTH];
} metadata_pair;

metadata_pair metadata_pairs[MAX_NUM_METADATA_PAIRS];
int num_metadata_pairs = 0;

void extract_metadata(char *line) {
    char identifier[MAX_IDENTIFIER_LENGTH];
    char *start_identifier, *start_metadata, *end_metadata;
    int identifier_length;

    start_identifier = strchr(line, ':');
    if (start_identifier == NULL) {
        return;
    }

    identifier_length = start_identifier - line;
    strncpy(identifier, line, identifier_length);
    identifier[identifier_length] = '\0';

    start_metadata = start_identifier + 1;
    end_metadata = strchr(start_metadata, '\n');
    if (end_metadata == NULL) {
        end_metadata = line + strlen(line);
    }

    strncpy(metadata_pairs[num_metadata_pairs].identifier, identifier, MAX_IDENTIFIER_LENGTH);
    strncpy(metadata_pairs[num_metadata_pairs].metadata, start_metadata, end_metadata - start_metadata);
    metadata_pairs[num_metadata_pairs].metadata[end_metadata - start_metadata] = '\0';
    num_metadata_pairs++;
}

int main() {
    char line[MAX_LINE_LENGTH];
    FILE *file;

    if ((file = fopen("metadata.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        extract_metadata(line);
    }

    fclose(file);

    printf("Extracted %d metadata pairs:\n", num_metadata_pairs);
    for (int i = 0; i < num_metadata_pairs; i++) {
        printf("Identifier: %s, Metadata: %s\n", metadata_pairs[i].identifier, metadata_pairs[i].metadata);
    }

    return 0;
}