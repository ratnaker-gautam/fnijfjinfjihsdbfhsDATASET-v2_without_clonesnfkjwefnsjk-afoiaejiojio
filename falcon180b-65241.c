//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 128

typedef struct {
    char *name;
    int value;
} metadata_t;

int get_metadata(char *filename, metadata_t *metadata) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_tokens = 0;
    int i = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: too many tokens in line\n");
                fclose(file);
                return -1;
            }
            if (i == 0) {
                metadata->name = strdup(token);
            } else if (i == 1) {
                metadata->value = atoi(token);
            }
            i++;
            num_tokens++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);
    return 0;
}

void print_metadata(metadata_t *metadata) {
    printf("Name: %s\n", metadata->name);
    printf("Value: %d\n", metadata->value);
}

int main(int argc, char *argv[]) {
    metadata_t metadata;
    int ret;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    ret = get_metadata(argv[1], &metadata);
    if (ret!= 0) {
        return ret;
    }

    print_metadata(&metadata);

    return 0;
}