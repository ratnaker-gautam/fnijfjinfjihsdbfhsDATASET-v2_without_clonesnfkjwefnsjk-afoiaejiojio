//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char *key;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    Metadata metadata = {NULL, NULL};
    char line[MAX_LINE_LENGTH];
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    int in_key = 0;
    int in_value = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (in_key) {
                if (line[i] == '=') {
                    in_key = 0;
                    in_value = 1;
                    metadata.key = strdup(key);
                    metadata.value = strdup(value);
                    key[0] = '\0';
                    value[0] = '\0';
                } else if (line[i] == '"') {
                    in_value =!in_value;
                } else {
                    strncat(key, &line[i], 1);
                }
            } else if (in_value) {
                if (line[i] == '"') {
                    in_value = 0;
                    metadata.value = strdup(value);
                    value[0] = '\0';
                } else {
                    strncat(value, &line[i], 1);
                }
            } else {
                if (line[i] == ':') {
                    in_key = 1;
                }
            }
        }
    }

    if (in_key || in_value) {
        fprintf(stderr, "Error: Invalid metadata format\n");
        return 1;
    }

    printf("Filename: %s\n", argv[1]);
    printf("Metadata:\n");
    printf("---------\n");

    if (metadata.key!= NULL) {
        printf("Key: %s\n", metadata.key);
        printf("Value: %s\n", metadata.value);
    } else {
        printf("No metadata found.\n");
    }

    fclose(fp);
    return 0;
}