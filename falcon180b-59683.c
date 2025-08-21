//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    metadata_t metadata = {NULL, NULL};
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        if (metadata.key!= NULL && metadata.value!= NULL) {
            fprintf(output_file, "%s: %s\n", metadata.key, metadata.value);
            free(metadata.key);
            free(metadata.value);
            metadata.key = NULL;
            metadata.value = NULL;
        }

        char *key_start = strstr(line, "key: ");
        if (key_start!= NULL) {
            char *key_end = strchr(key_start, '\n');
            if (key_end!= NULL) {
                *key_end = '\0';
                metadata.key = strdup(key_start + strlen("key: "));
            }
        }

        char *value_start = strstr(line, "value: ");
        if (value_start!= NULL) {
            char *value_end = strchr(value_start, '\n');
            if (value_end!= NULL) {
                *value_end = '\0';
                metadata.value = strdup(value_start + strlen("value: "));
            }
        }
    }

    if (metadata.key!= NULL && metadata.value!= NULL) {
        fprintf(output_file, "%s: %s\n", metadata.key, metadata.value);
        free(metadata.key);
        free(metadata.value);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}