//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} metadata_t;

metadata_t *metadata_create(char *key, char *value) {
    metadata_t *meta = (metadata_t *)malloc(sizeof(metadata_t));
    meta->key = strdup(key);
    meta->value = strdup(value);
    return meta;
}

void metadata_destroy(metadata_t *meta) {
    free(meta->key);
    free(meta->value);
    free(meta);
}

void metadata_print(metadata_t *meta) {
    printf("%s: %s\n", meta->key, meta->value);
}

metadata_t *metadata_parse_line(char *line) {
    char *key_start = line;
    char *value_start = strchr(line, ':');
    if (value_start == NULL) {
        return NULL;
    }
    *value_start = '\0';
    char *key = strdup(key_start);
    char *value = strdup(value_start + 1);
    return metadata_create(key, value);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    metadata_t *meta = NULL;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *comment_start = strchr(line, '#');
        if (comment_start!= NULL) {
            *comment_start = '\0';
        }
        line[strcspn(line, "\r\n")] = '\0';
        metadata_t *new_meta = metadata_parse_line(line);
        if (new_meta!= NULL) {
            if (meta == NULL) {
                meta = new_meta;
            } else {
                metadata_destroy(meta);
                meta = new_meta;
            }
        }
    }

    fclose(fp);

    if (meta!= NULL) {
        metadata_print(meta);
    } else {
        printf("No metadata found in file.\n");
    }

    return 0;
}