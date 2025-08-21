//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} Metadata;

static Metadata *metadata = NULL;
static int metadata_count = 0;

void add_metadata(char *key, char *value) {
    if (metadata_count == 0) {
        metadata = malloc(sizeof(Metadata));
        metadata->key = strdup(key);
        metadata->value = strdup(value);
        metadata_count++;
    } else {
        metadata = realloc(metadata, sizeof(Metadata) * metadata_count + 1);
        metadata[metadata_count - 1].key = strdup(key);
        metadata[metadata_count - 1].value = strdup(value);
        metadata_count++;
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *key, *value;
    int in_metadata = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (in_metadata) {
            if (line[0] == '\n') {
                in_metadata = 0;
            } else {
                key = strtok(line, ":");
                value = strtok(NULL, ":");
                add_metadata(key, value);
            }
        } else {
            if (strncmp(line, "Metadata:", 9) == 0) {
                in_metadata = 1;
            }
        }
    }

    for (int i = 0; i < metadata_count; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}