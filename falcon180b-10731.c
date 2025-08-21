//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    char *value;
} metadata_pair;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    char *metadata_start = NULL;
    int metadata_len = 0;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (metadata_start == NULL) { // start of metadata not found yet
            if (strstr(line, "metadata")!= NULL) {
                metadata_start = strstr(line, "metadata");
            }
        } else { // metadata start found, extract key-value pairs
            char *key_start = metadata_start + 9; // "metadata" has 9 characters
            char *key_end = strchr(key_start, ':');
            if (key_end == NULL) {
                metadata_len += strlen(key_start);
                continue;
            }
            *key_end = '\0';
            char *value_start = key_end + 1;
            char *value_end = strchr(value_start, '\n');
            if (value_end == NULL) {
                metadata_len += strlen(value_start);
                continue;
            }
            *value_end = '\0';

            metadata_pair *pair = (metadata_pair *)malloc(sizeof(metadata_pair));
            pair->name = strdup(key_start);
            pair->value = strdup(value_start);

            printf("Name: %s\nValue: %s\n", pair->name, pair->value);

            free(pair->name);
            free(pair->value);
            free(pair);
        }
    }

    fclose(fp);
    return 0;
}