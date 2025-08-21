//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYS 100
#define MAX_VALUES 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} KeyValue;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *pos;
    KeyValue keys[MAX_KEYS];
    int num_keys = 0;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Can't open input file %s\n", argv[1]);
        return 1;
    }

    printf("Reading metadata from %s...\n", argv[1]);

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        pos = strchr(line, ':');
        if (pos == NULL) {
            continue;
        }

        *pos = '\0';
        pos++;
        while (isspace(*pos)) {
            pos++;
        }

        KeyValue *key = &keys[num_keys++];
        key->key = strdup(line);
        key->value = strdup(pos);
    }

    fclose(fp);

    printf("Writing extracted metadata to %s...\n", argv[2]);

    fp = fopen(argv[2], "w");
    if (fp == NULL) {
        printf("Error: Can't open output file %s\n", argv[2]);
        return 1;
    }

    for (int i = 0; i < num_keys; i++) {
        fprintf(fp, "%s: %s\n", keys[i].key, keys[i].value);
    }

    fclose(fp);

    printf("Metadata extraction completed successfully.\n");

    return 0;
}