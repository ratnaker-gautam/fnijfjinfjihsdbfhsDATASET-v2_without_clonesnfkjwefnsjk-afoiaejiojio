//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 100
#define MAX_VAL_LEN 1000

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VAL_LEN];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    metadata_t metadata[MAX_KEY_LEN];
    int num_metadata = 0;

    char line[MAX_VAL_LEN];
    while (fgets(line, MAX_VAL_LEN, fp)!= NULL) {
        if (strncmp(line, "key=", 4) == 0) {
            char *key = line + 4;
            int len = strlen(key);

            if (len >= MAX_KEY_LEN) {
                fprintf(stderr, "Error: Key is too long: '%s'\n", key);
                fclose(fp);
                return 1;
            }

            strcpy(metadata[num_metadata].key, key);
            metadata[num_metadata].value[0] = '\0';
            num_metadata++;
        } else if (strncmp(line, "value=", 6) == 0) {
            char *value = line + 6;
            int len = strlen(value);

            if (len >= MAX_VAL_LEN) {
                fprintf(stderr, "Error: Value is too long: '%s'\n", value);
                fclose(fp);
                return 1;
            }

            strcpy(metadata[num_metadata - 1].value, value);
        }
    }

    fclose(fp);

    if (num_metadata == 0) {
        fprintf(stderr, "Error: No metadata found in file '%s'\n", argv[1]);
        return 1;
    }

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}