//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[64];
    char type[16];
    int size;
} Metadata;

void extract_metadata(char *line, Metadata *metadata) {
    char *token;

    token = strtok(line, " ");
    strcpy(metadata->name, token);

    token = strtok(NULL, " ");
    strcpy(metadata->type, token);

    token = strtok(NULL, " ");
    metadata->size = atoi(token);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata[128];
    int num_metadata = 0;

    if ((file = fopen("example.bin", "rb")) == NULL) {
        perror("Error opening file");
        return 1;
    }

    printf("Metadata extracted from example.bin:\n");
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        if (strncmp(line, "DATA:", 5) == 0) {
            extract_metadata(line + 5, &metadata[num_metadata]);
            num_metadata++;
        }
    }

    fclose(file);

    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s, Size: %d\n", metadata[i].name, metadata[i].type, metadata[i].size);
    }

    return 0;
}