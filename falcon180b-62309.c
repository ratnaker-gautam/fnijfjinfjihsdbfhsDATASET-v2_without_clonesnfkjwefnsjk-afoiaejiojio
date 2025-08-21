//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024 // Maximum length of a line in the input file
#define MAX_KEY_LEN 64 // Maximum length of a metadata key
#define MAX_VAL_LEN 256 // Maximum length of a metadata value

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc!= 3) {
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

    metadata_t metadata;
    memset(&metadata, 0, sizeof(metadata));

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, input_file)!= NULL) {
        char *key_start = strchr(line, ':');
        if (key_start == NULL) {
            continue;
        }

        *key_start = '\0';
        strncpy(metadata.key, line, MAX_KEY_LEN);
        metadata.key[MAX_KEY_LEN - 1] = '\0';

        char *value_start = key_start + 1;
        strncpy(metadata.value, value_start, MAX_VAL_LEN);
        metadata.value[MAX_VAL_LEN - 1] = '\0';

        fprintf(output_file, "Key: %s\nValue: %s\n\n", metadata.key, metadata.value);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}