//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEYS 10
#define MAX_KEY_SIZE 32
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Metadata;

int main(int argc, char** argv) {
    FILE* input_file = NULL;
    char line[MAX_LINE_SIZE];
    Metadata metadata[MAX_KEYS];
    int num_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        if (num_metadata >= MAX_KEYS) {
            printf("Error: too many metadata items.\n");
            exit(1);
        }

        char* key_start = strstr(line, ":");
        if (key_start == NULL) {
            continue;
        }

        key_start += 1;
        char* key_end = strchr(key_start, ':');
        if (key_end == NULL) {
            continue;
        }

        int key_length = key_end - key_start;
        if (key_length >= MAX_KEY_SIZE) {
            printf("Error: metadata key is too long.\n");
            exit(1);
        }

        strncpy(metadata[num_metadata].key, key_start, key_length);
        metadata[num_metadata].key[key_length] = '\0';

        char* value_start = key_end + 1;
        char* value_end = strchr(value_start, '\n');
        if (value_end == NULL) {
            continue;
        }

        int value_length = value_end - value_start;
        if (value_length >= MAX_VALUE_SIZE) {
            printf("Error: metadata value is too long.\n");
            exit(1);
        }

        strncpy(metadata[num_metadata].value, value_start, value_length);
        metadata[num_metadata].value[value_length] = '\0';

        num_metadata++;
    }

    fclose(input_file);

    printf("Number of metadata items: %d\n", num_metadata);

    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}