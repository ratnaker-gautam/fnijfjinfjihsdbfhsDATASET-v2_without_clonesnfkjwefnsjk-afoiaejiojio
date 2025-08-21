//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void addMetadata(Metadata *metadata, const char *key, const char *value) {
    strncpy(metadata->key, key, MAX_KEY_LENGTH);
    strncpy(metadata->value, value, MAX_VALUE_LENGTH);
}

bool readLine(FILE *file, char *line, size_t lineSize) {
    char c;
    size_t i = 0;
    while ((c = fgetc(file))!= EOF && i < lineSize - 1) {
        if (c == '\n') {
            line[i] = '\0';
            return true;
        }
        line[i++] = c;
    }
    if (i == 0) {
        return false;
    }
    line[i] = '\0';
    return true;
}

bool parseMetadata(const char *line, Metadata *metadata) {
    char *keyEnd = strchr(line, ':');
    if (keyEnd == NULL) {
        return false;
    }
    *keyEnd = '\0';
    strcpy(metadata->key, line);
    metadata->value[0] = '\0';
    return true;
}

void printMetadata(const Metadata *metadata) {
    printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    Metadata metadata;
    char line[MAX_LINE_LENGTH];
    while (readLine(file, line, MAX_LINE_LENGTH)) {
        if (line[0] == '#' && strstr(line, "Metadata")!= NULL) {
            if (parseMetadata(line, &metadata)) {
                printf("Found metadata: ");
                printMetadata(&metadata);
            }
        }
    }
    fclose(file);
    return 0;
}