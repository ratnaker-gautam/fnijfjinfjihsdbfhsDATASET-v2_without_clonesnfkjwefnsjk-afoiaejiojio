//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    char *value;
} Metadata;

void parse_line(char *line, Metadata *metadata) {
    char *key, *value;
    char *token = strtok(line, ":");
    while (token!= NULL) {
        key = strtok(token, "=");
        value = strtok(NULL, "=");
        if (key!= NULL && value!= NULL) {
            metadata->name = strdup(key);
            metadata->value = strdup(value);
            break;
        }
        token = strtok(NULL, ":");
    }
}

void print_metadata(Metadata *metadata) {
    printf("Name: %s\n", metadata->name);
    printf("Value: %s\n", metadata->value);
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    Metadata metadata;

    file = fopen("metadata.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        parse_line(line, &metadata);
        print_metadata(&metadata);
    }

    fclose(file);
    return 0;
}