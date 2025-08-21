//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    int key_index = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "key=", 4) == 0) {
            strncpy(metadata.key, line + 4, MAX_KEY_LENGTH);
            metadata.key[MAX_KEY_LENGTH - 1] = '\0';
            key_index++;
        } else if (strncmp(line, "value=", 6) == 0) {
            strncpy(metadata.value, line + 6, MAX_VALUE_LENGTH);
            metadata.value[MAX_VALUE_LENGTH - 1] = '\0';
        }
    }

    fclose(file);

    if (key_index == 0) {
        printf("Error: No metadata found in file.\n");
        return 1;
    }

    printf("Metadata:\n");
    for (int i = 0; i < key_index; i++) {
        printf("Key: %s\nValue: %s\n", metadata.key[i], metadata.value[i]);
    }

    return 0;
}