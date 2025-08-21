//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

struct metadata_key_value {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct metadata_key_value metadata[10];
    int num_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *key = strtok(line, ":");
        char *value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        if (num_metadata >= 10) {
            printf("Error: too many metadata fields\n");
            exit(1);
        }

        strcpy(metadata[num_metadata].key, key);
        strcpy(metadata[num_metadata].value, value);
        num_metadata++;
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}