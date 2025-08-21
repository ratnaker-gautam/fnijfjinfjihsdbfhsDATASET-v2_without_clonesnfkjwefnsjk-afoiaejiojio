//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Failed to open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    metadata_t metadata;
    int in_metadata = 0;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (in_metadata) {
            if (line[0] == '}') {
                printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
                in_metadata = 0;
            } else if (strlen(line) > 1 && line[0] == '\"' && line[strlen(line) - 1] == '\"') {
                strncpy(metadata.value, line + 1, strlen(line) - 2);
                metadata.value[strlen(line) - 2] = '\0';
            }
        } else if (line[0] == '{') {
            in_metadata = 1;
            strcpy(metadata.key, "");
        }
    }

    if (in_metadata) {
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    }

    fclose(fp);
    return 0;
}