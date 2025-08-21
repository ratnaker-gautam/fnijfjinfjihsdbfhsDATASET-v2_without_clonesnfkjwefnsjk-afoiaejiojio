//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LEN 1024
#define MAX_KEY_LEN 64
#define MAX_VALUE_LEN 1024

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    metadata_t metadata;
    bool is_metadata = false;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (is_metadata) {
            char *key_start = line;
            char *value_start = NULL;

            while (*key_start!= ':' && *key_start!= '\0') {
                key_start++;
            }

            if (*key_start == ':') {
                *key_start = '\0';
                value_start = key_start + 1;
                while (isspace(*value_start)) {
                    value_start++;
                }
            } else {
                fprintf(stderr, "Error: invalid metadata format\n");
                return 1;
            }

            strncpy(metadata.key, key_start, MAX_KEY_LEN);
            strncpy(metadata.value, value_start, MAX_VALUE_LEN);

            printf("Key: %s\n", metadata.key);
            printf("Value: %s\n", metadata.value);

            is_metadata = false;
        } else if (strncmp(line, "metadata:", 8) == 0) {
            is_metadata = true;
        }
    }

    fclose(fp);
    return 0;
}