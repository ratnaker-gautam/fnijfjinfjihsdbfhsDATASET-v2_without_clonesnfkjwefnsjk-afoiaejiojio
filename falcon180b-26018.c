//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

metadata_t *metadata_create(char *key, char *value) {
    metadata_t *m = (metadata_t *)malloc(sizeof(metadata_t));
    m->key = strdup(key);
    m->value = strdup(value);
    return m;
}

void metadata_free(metadata_t *m) {
    free(m->key);
    free(m->value);
    free(m);
}

void metadata_print(metadata_t *m) {
    printf("key: %s\nvalue: %s\n", m->key, m->value);
}

int main() {
    char line[MAX_LINE_LENGTH];
    metadata_t *metadata = NULL;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *key_start = strstr(line, "metadata:");
        if (key_start!= NULL) {
            char *key_end = strchr(key_start, ':');
            if (key_end!= NULL) {
                *key_end = '\0';
                char *key = key_start + strlen("metadata:");
                char *value_start = key_end + 1;
                char *value_end = strchr(value_start, '\n');
                if (value_end!= NULL) {
                    *value_end = '\0';
                    char *value = value_start;
                    metadata = metadata_create(key, value);
                }
            }
        }
    }

    if (metadata!= NULL) {
        metadata_print(metadata);
        metadata_free(metadata);
    }

    return 0;
}