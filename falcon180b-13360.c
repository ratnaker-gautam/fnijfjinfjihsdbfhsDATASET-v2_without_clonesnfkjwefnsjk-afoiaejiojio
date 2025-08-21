//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    int in_metadata = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        if (in_metadata) {
            if (strlen(line) < MAX_VALUE_LENGTH) {
                strcat(metadata.value, line);
            } else {
                fprintf(stderr, "Value too long: %s\n", line);
            }
        } else {
            if (line[0] == '@') {
                in_metadata = 1;
                metadata.key[0] = '\0';
                strcat(metadata.key, line + 1);
            }
        }
    }

    if (in_metadata) {
        metadata.value[strcspn(metadata.value, "\n")] = '\0';
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    } else {
        fprintf(stderr, "No metadata found in file\n");
    }

    fclose(file);
    return 0;
}