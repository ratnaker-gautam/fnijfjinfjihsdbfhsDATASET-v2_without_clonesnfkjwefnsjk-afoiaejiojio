//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    metadata_t *metadata = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            char *name_start = strchr(line, ':');
            if (name_start!= NULL) {
                *name_start = '\0';
                name_start++;
                if (metadata == NULL) {
                    metadata = malloc(sizeof(metadata_t));
                    if (metadata == NULL) {
                        fprintf(stderr, "Out of memory\n");
                        fclose(file);
                        return 1;
                    }
                    metadata->name = strdup(line + 5);
                    metadata->value = NULL;
                } else {
                    free(metadata->value);
                    metadata->value = strdup(name_start);
                }
            }
        } else if (strncmp(line, "Value:", 6) == 0) {
            char *value_start = strchr(line, ':');
            if (value_start!= NULL) {
                *value_start = '\0';
                value_start++;
                if (metadata!= NULL) {
                    free(metadata->value);
                    metadata->value = strdup(value_start);
                }
            }
        }
    }

    fclose(file);

    if (metadata!= NULL) {
        printf("Name: %s\n", metadata->name);
        printf("Value: %s\n", metadata->value);
    } else {
        printf("No metadata found\n");
    }

    free(metadata);
    return 0;
}