//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} Metadata;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *metadata_start = NULL;
    int metadata_length = 0;
    Metadata metadata[10];
    int metadata_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        metadata_length += strlen(line);
        if (metadata_length >= MAX_LINE_LENGTH) {
            printf("Metadata too long.\n");
            fclose(file);
            return 1;
        }

        if (metadata_start == NULL && strstr(line, "metadata")!= NULL) {
            metadata_start = line;
        } else if (metadata_start!= NULL) {
            char *equal_pos = strchr(line, '=');
            if (equal_pos!= NULL) {
                *equal_pos = '\0';
                metadata[metadata_count].key = strdup(line);
                metadata[metadata_count].value = strdup(equal_pos + 1);
                metadata_count++;
            }
        }
    }

    if (metadata_start == NULL) {
        printf("No metadata found.\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    printf("Filename: %s\n", argv[1]);
    for (int i = 0; i < metadata_count; i++) {
        printf("  %s: %s\n", metadata[i].key, metadata[i].value);
    }

    for (int i = 0; i < metadata_count; i++) {
        free(metadata[i].key);
        free(metadata[i].value);
    }

    return 0;
}