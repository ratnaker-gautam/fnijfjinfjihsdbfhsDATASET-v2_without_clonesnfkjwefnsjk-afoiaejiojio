//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char* key;
    char* value;
} metadata_t;

metadata_t* new_metadata(char* key, char* value) {
    metadata_t* md = malloc(sizeof(metadata_t));
    md->key = strdup(key);
    md->value = strdup(value);
    return md;
}

void free_metadata(metadata_t* md) {
    if (md) {
        free(md->key);
        free(md->value);
        free(md);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    metadata_t* metadata = NULL;
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (strstr(line, "metadata")) {
            char* key = strtok(line, " ");
            char* value = strtok(NULL, " ");
            metadata = new_metadata(key, value);
        } else if (strstr(line, "endmetadata")) {
            if (metadata) {
                printf("Metadata: %s = %s\n", metadata->key, metadata->value);
                free_metadata(metadata);
                metadata = NULL;
            }
        }
    }

    fclose(fp);
    return 0;
}