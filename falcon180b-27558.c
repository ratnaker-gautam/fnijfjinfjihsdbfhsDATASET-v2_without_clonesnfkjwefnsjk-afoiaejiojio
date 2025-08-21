//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 256
#define MAX_VALUE_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Metadata;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    Metadata metadata;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *key_start = strstr(line, ":");
        if (key_start == NULL) {
            continue;
        }

        char *key_end = strchr(key_start, ':');
        if (key_end == NULL) {
            continue;
        }

        *key_end = '\0';
        strncpy(metadata.key, key_start + 1, MAX_KEY_SIZE);
        metadata.key[MAX_KEY_SIZE - 1] = '\0';

        char *value_start = key_end + 2;
        strncpy(metadata.value, value_start, MAX_VALUE_SIZE);
        metadata.value[MAX_VALUE_SIZE - 1] = '\0';

        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    }

    fclose(fp);
    return 0;
}