//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYS 10
#define MAX_VALUES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int num_metadata = 0;
    metadata_t metadata[MAX_KEYS];

    char line[MAX_VALUE_LENGTH];
    char *token = NULL;
    while ((fgets(line, MAX_VALUE_LENGTH, file))!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (num_metadata >= MAX_KEYS) {
            printf("Maximum number of metadata reached.\n");
            break;
        }

        strcpy(metadata[num_metadata].key, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Invalid metadata format: %s\n", line);
            continue;
        }

        strcpy(metadata[num_metadata].value, token);
        num_metadata++;
    }

    fclose(file);

    printf("Number of metadata: %d\n", num_metadata);

    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s, Value: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}