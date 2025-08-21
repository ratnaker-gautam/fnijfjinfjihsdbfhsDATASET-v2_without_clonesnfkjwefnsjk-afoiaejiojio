//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_META_KEYS 100
#define MAX_META_VALUES 100
#define MAX_META_SIZE 1024

typedef struct {
    char key[MAX_META_KEYS];
    char value[MAX_META_VALUES];
} metadata_t;

int read_metadata(char *filename, metadata_t *metadata) {
    FILE *fp;
    char line[MAX_META_SIZE];
    char *key, *value;
    int count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }

    while (fgets(line, MAX_META_SIZE, fp)!= NULL) {
        if (count >= MAX_META_KEYS) {
            printf("Error: too many metadata keys\n");
            fclose(fp);
            return 1;
        }

        key = strtok(line, ":");
        if (key == NULL) {
            printf("Error: invalid metadata format\n");
            fclose(fp);
            return 1;
        }

        value = strtok(NULL, ":");
        if (value == NULL) {
            printf("Error: invalid metadata format\n");
            fclose(fp);
            return 1;
        }

        strncpy(metadata[count].key, key, MAX_META_KEYS - 1);
        strncpy(metadata[count].value, value, MAX_META_VALUES - 1);
        count++;
    }

    fclose(fp);
    return 0;
}

int write_metadata(char *filename, metadata_t *metadata) {
    FILE *fp;
    int count;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }

    for (count = 0; count < MAX_META_KEYS; count++) {
        if (metadata[count].key[0]!= '\0') {
            fprintf(fp, "%s:%s\n", metadata[count].key, metadata[count].value);
        }
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    metadata_t metadata[MAX_META_KEYS];
    int i;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    if (read_metadata(argv[1], metadata)!= 0) {
        return 1;
    }

    if (write_metadata(argv[2], metadata)!= 0) {
        return 1;
    }

    return 0;
}