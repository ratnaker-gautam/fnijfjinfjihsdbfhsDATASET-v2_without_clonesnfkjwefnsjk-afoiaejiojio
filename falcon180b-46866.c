//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void extract_metadata(const char* file_path, Metadata* metadata) {
    FILE* file = fopen(file_path, "r");
    if (file == NULL) {
        printf("Error: could not open file %s.\n", file_path);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* key = strtok(line, ": ");
        char* value = strtok(NULL, ": ");
        if (key == NULL || value == NULL) {
            continue;
        }

        strncpy(metadata->key, key, MAX_KEY_LENGTH - 1);
        strncpy(metadata->value, value, MAX_VALUE_LENGTH - 1);
        metadata->key[MAX_KEY_LENGTH - 1] = '\0';
        metadata->value[MAX_VALUE_LENGTH - 1] = '\0';

        printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    Metadata metadata;
    extract_metadata(argv[1], &metadata);

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not open file %s.\n", argv[2]);
        exit(1);
    }

    fprintf(output_file, "{\n");
    for (int i = 0; i < 10; i++) {
        fprintf(output_file, "    \"key%d\": \"value%d\",\n", i, i);
    }
    fprintf(output_file, "}\n");

    fclose(output_file);
    return 0;
}