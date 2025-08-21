//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} Metadata;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    Metadata metadata[MAX_TOKENS];
    int num_tokens = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 2;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, ": ");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many metadata tokens in file '%s'\n", argv[1]);
                return 3;
            }
            metadata[num_tokens].name = strdup(token);
            token = strtok(NULL, ": ");
            if (token == NULL) {
                printf("Error: missing value for metadata token in file '%s'\n", argv[1]);
                return 4;
            }
            metadata[num_tokens].value = strdup(token);
            num_tokens++;
            token = strtok(NULL, ": ");
        }
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    for (int i = 0; i < num_tokens; i++) {
        printf("Name: %s\nValue: %s\n", metadata[i].name, metadata[i].value);
    }

    for (int i = 0; i < num_tokens; i++) {
        free(metadata[i].name);
        free(metadata[i].value);
    }

    return 0;
}