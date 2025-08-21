//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} metadata_t;

metadata_t metadata[MAX_TOKENS];
int num_metadata = 0;

char *get_next_token(char *line) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        line = NULL;
        token = strtok(line, ":");
    }
    return token;
}

void add_metadata(char *name, char *value) {
    if (num_metadata >= MAX_TOKENS) {
        printf("Error: Maximum number of metadata tokens reached.\n");
        exit(1);
    }
    metadata[num_metadata].name = strdup(name);
    metadata[num_metadata].value = strdup(value);
    num_metadata++;
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *filename = "metadata.txt";

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *name = get_next_token(line);
        char *value = get_next_token(line);
        if (name!= NULL && value!= NULL) {
            add_metadata(name, value);
        }
    }

    fclose(file);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].name, metadata[i].value);
    }

    return 0;
}