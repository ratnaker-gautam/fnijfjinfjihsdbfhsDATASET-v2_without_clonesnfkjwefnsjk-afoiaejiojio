//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    int in_metadata = 0;
    metadata_t *metadata = NULL;

    if (argc!= 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, ":");
        if (token!= NULL && strcmp(token, "metadata") == 0) {
            in_metadata = 1;
            metadata = malloc(sizeof(metadata_t));
            metadata->name = NULL;
            metadata->value = NULL;
        } else if (in_metadata && token!= NULL) {
            if (metadata->name == NULL) {
                metadata->name = strdup(token);
            } else if (metadata->value == NULL) {
                metadata->value = strdup(token);
            }
        }
    }

    if (in_metadata && metadata!= NULL) {
        printf("Name: %s\nValue: %s\n", metadata->name, metadata->value);
        free(metadata->name);
        free(metadata->value);
        free(metadata);
    }

    fclose(fp);
    return 0;
}