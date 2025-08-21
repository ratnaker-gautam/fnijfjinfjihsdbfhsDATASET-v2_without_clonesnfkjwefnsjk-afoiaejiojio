//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_pair_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file\n");
        return 1;
    }

    metadata_pair_t metadata_pairs[100];
    int num_metadata_pairs = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *key_start = strchr(line, ':');
        if (key_start == NULL) {
            continue;
        }

        *key_start = '\0';
        key_start++;
        char *key_end = strchr(key_start, ':');
        if (key_end == NULL) {
            continue;
        }

        *key_end = '\0';
        key_end++;
        char *value_start = strchr(key_end, ':');
        if (value_start == NULL) {
            continue;
        }

        *value_start = '\0';
        value_start++;

        if (num_metadata_pairs >= 100) {
            printf("Error: Too many metadata pairs\n");
            fclose(input_file);
            return 1;
        }

        strncpy(metadata_pairs[num_metadata_pairs].key, key_start, MAX_KEY_LENGTH - 1);
        strncpy(metadata_pairs[num_metadata_pairs].value, value_start, MAX_VALUE_LENGTH - 1);
        metadata_pairs[num_metadata_pairs].key[MAX_KEY_LENGTH - 1] = '\0';
        metadata_pairs[num_metadata_pairs].value[MAX_VALUE_LENGTH - 1] = '\0';

        num_metadata_pairs++;
    }

    fclose(input_file);

    printf("Metadata pairs:\n");
    for (int i = 0; i < num_metadata_pairs; i++) {
        printf("Key: %s\nValue: %s\n", metadata_pairs[i].key, metadata_pairs[i].value);
    }

    return 0;
}