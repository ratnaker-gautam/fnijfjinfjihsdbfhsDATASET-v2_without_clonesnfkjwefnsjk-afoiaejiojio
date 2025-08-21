//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50
#define DELIM " \t\r\n\a"

typedef struct {
    char *name;
    char *value;
} metadata_t;

int parse_metadata(char *line, metadata_t *metadata) {
    char *delim = strdup(DELIM);
    char *token = strtok(line, delim);
    int tokens = 0;

    while (token!= NULL) {
        if (tokens >= MAX_TOKENS) {
            printf("Error: Too many metadata tokens\n");
            return -1;
        }

        if (strlen(token) >= MAX_TOKEN_LEN) {
            printf("Error: Metadata token too long\n");
            return -1;
        }

        metadata->name = strdup(token);
        token = strtok(NULL, delim);

        if (token == NULL) {
            printf("Error: Missing metadata value\n");
            return -1;
        }

        metadata->value = strdup(token);
        tokens++;
        token = strtok(NULL, delim);
    }

    if (tokens < 2) {
        printf("Error: Invalid metadata format\n");
        return -1;
    }

    return 0;
}

int main() {
    char line[1024];
    metadata_t metadata;

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        if (parse_metadata(line, &metadata) == 0) {
            printf("Name: %s\nValue: %s\n", metadata.name, metadata.value);
        } else {
            continue;
        }
    }

    return 0;
}