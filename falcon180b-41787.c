//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 64
#define MAX_VAL_LEN 256
#define MAX_LINE_LEN 1024

typedef struct {
    char key[MAX_KEY_LEN];
    char val[MAX_VAL_LEN];
} metadata_t;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    metadata_t metadata[MAX_KEY_LEN];
    int num_metadata = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (line[0] == '#') {
            char *key = strchr(line, ':');
            if (key!= NULL) {
                strncpy(metadata[num_metadata].key, line, key - line);
                metadata[num_metadata].key[MAX_KEY_LEN - 1] = '\0';
                strncpy(metadata[num_metadata].val, key + 1, MAX_VAL_LEN - 1);
                metadata[num_metadata].val[MAX_VAL_LEN - 1] = '\0';
                num_metadata++;
            }
        }
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].val);
    }

    return 0;
}