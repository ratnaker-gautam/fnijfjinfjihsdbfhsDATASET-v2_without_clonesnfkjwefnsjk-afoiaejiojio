//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYS 50
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200

struct key_value {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
};

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *key, *value;
    int num_keys = 0;
    struct key_value *metadata;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 2;
    }

    metadata = (struct key_value *) malloc(MAX_NUM_KEYS * sizeof(struct key_value));
    if (metadata == NULL) {
        printf("Error: Could not allocate memory for metadata.\n");
        fclose(input_file);
        return 3;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        key = strtok(line, ":");
        value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        if (num_keys >= MAX_NUM_KEYS) {
            printf("Error: Too many metadata keys.\n");
            fclose(input_file);
            free(metadata);
            return 4;
        }

        strncpy(metadata[num_keys].key, key, MAX_KEY_LENGTH);
        strncpy(metadata[num_keys].value, value, MAX_VALUE_LENGTH);
        num_keys++;
    }

    fclose(input_file);

    printf("Metadata:\n");
    for (int i = 0; i < num_keys; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }

    free(metadata);
    return 0;
}