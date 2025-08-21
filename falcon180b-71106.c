//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_KEY_LEN 64
#define MAX_VAL_LEN 128

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} metadata_t;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    metadata_t metadata;
    int in_metadata = 0;

    if (argc < 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (in_metadata) {
            if (strncmp(line, "key=", 4) == 0) {
                strncpy(metadata.key, line + 4, MAX_KEY_LEN - 1);
                metadata.key[MAX_KEY_LEN - 1] = '\0';
            } else if (strncmp(line, "val=", 4) == 0) {
                strncpy(metadata.val, line + 4, MAX_VAL_LEN - 1);
                metadata.val[MAX_VAL_LEN - 1] = '\0';
            }
        } else {
            if (strncmp(line, "metadata=", 9) == 0) {
                in_metadata = 1;
            }
        }
    }

    if (in_metadata) {
        printf("Key: %s\n", metadata.key);
        printf("Val: %s\n", metadata.val);
    } else {
        printf("No metadata found.\n");
    }

    fclose(fp);
    return 0;
}