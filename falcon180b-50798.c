//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdarg.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 50
#define MAX_TOKEN_LENGTH 64

typedef struct {
    char *name;
    char *value;
} metadata_t;

metadata_t *metadata;
int num_metadata;

void add_metadata(char *name, char *value) {
    if (num_metadata >= MAX_TOKENS) {
        fprintf(stderr, "Error: Too many metadata tokens.\n");
        exit(1);
    }
    metadata[num_metadata].name = strdup(name);
    metadata[num_metadata].value = strdup(value);
    num_metadata++;
}

void print_metadata() {
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].name, metadata[i].value);
    }
}

int main(int argc, char *argv[]) {
    metadata = malloc(sizeof(metadata_t) * MAX_TOKENS);
    num_metadata = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *token = strtok(line, ":");
        while (token!= NULL) {
            char *name = strtok(token, " ");
            char *value = strtok(NULL, " ");
            if (name!= NULL && value!= NULL) {
                add_metadata(name, value);
            }
            token = strtok(NULL, ":");
        }
    }

    print_metadata();

    return 0;
}