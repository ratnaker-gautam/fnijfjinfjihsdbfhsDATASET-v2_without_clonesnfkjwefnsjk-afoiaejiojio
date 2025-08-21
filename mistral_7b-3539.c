//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_METADATA_SIZE 256

typedef struct metadata {
    char key[32];
    char value[MAX_METADATA_SIZE];
} Metadata;

void extract_metadata(const char *input_file, Metadata metadata[]) {
    FILE *fp;
    char line[1024], *token;
    int i = 0;

    fp = fopen(input_file, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, ":");
        if (token != NULL) {
            strcpy(metadata[i].key, token);
            token = strtok(NULL, "\n");
            if (token != NULL) {
                strcpy(metadata[i].value, token);
                i++;
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    Metadata metadata[10];
    char *input_file;

    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = argv[1];
    extract_metadata(input_file, metadata);

    printf("Metadata extracted from %s:\n", input_file);
    for (int i = 0; i < argc - 1; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}