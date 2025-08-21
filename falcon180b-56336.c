//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_KEY_LEN 32
#define MAX_VALUE_LEN 256

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Metadata;

void parse_line(char *line, Metadata *metadata) {
    char *key = NULL;
    char *value = NULL;
    char *delim = "=";
    char *token = strtok(line, delim);
    while (token!= NULL) {
        if (metadata->key[0] == '\0') {
            strncpy(metadata->key, token, MAX_KEY_LEN - 1);
        } else if (metadata->value[0] == '\0') {
            strncpy(metadata->value, token, MAX_VALUE_LEN - 1);
        }
        token = strtok(NULL, delim);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    Metadata metadata;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        if (line[0] == '#') {
            continue;
        }
        parse_line(line, &metadata);
        printf("Key: %s\nValue: %s\n\n", metadata.key, metadata.value);
    }

    fclose(file);
    return 0;
}