//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

void read_line(FILE *file, char *buffer) {
    char c;
    int i = 0;
    while ((c = fgetc(file))!= EOF && c!= '\n') {
        if (i < MAX_LINE_LENGTH - 1) {
            buffer[i++] = c;
        }
    }
    buffer[i] = '\0';
}

void parse_metadata(char *line, Metadata *metadata) {
    char *key_start = line;
    char *value_start = strstr(line, ": ");
    if (value_start == NULL) {
        return;
    }
    *value_start = '\0';
    value_start += 2;
    strncpy(metadata->key, key_start, MAX_KEY_LENGTH - 1);
    strncpy(metadata->value, value_start, MAX_VALUE_LENGTH - 1);
}

void print_metadata(Metadata *metadata) {
    printf("Key: %s\nValue: %s\n", metadata->key, metadata->value);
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
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_metadata(line, &metadata);
        print_metadata(&metadata);
    }

    fclose(file);
    return 0;
}