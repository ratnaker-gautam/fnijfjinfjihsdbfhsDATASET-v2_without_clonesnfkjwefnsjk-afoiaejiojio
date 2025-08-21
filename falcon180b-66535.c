//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    metadata_t metadata[10];
    int num_metadata = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (num_metadata >= 10) {
            printf("Error: Too many metadata entries.\n");
            fclose(fp);
            return 1;
        }

        strncpy(metadata[num_metadata].key, token, MAX_KEY_LENGTH);
        metadata[num_metadata].key[MAX_KEY_LENGTH - 1] = '\0';

        token = strtok(NULL, ":");
        if (token == NULL) {
            printf("Error: Missing value for key '%s'.\n", metadata[num_metadata].key);
            fclose(fp);
            return 1;
        }

        strncpy(metadata[num_metadata].value, token, MAX_VALUE_LENGTH);
        metadata[num_metadata].value[MAX_VALUE_LENGTH - 1] = '\0';

        num_metadata++;
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}