//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata;
    int in_metadata = 0;
    char *key_start = NULL;
    char *value_start = NULL;

    if (argc < 2) {
        printf("Usage: %s [input_file]\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        int line_length = strlen(line);
        if (line_length > 0 && line[line_length - 1] == '\n') {
            line[--line_length] = '\0';
        }

        if (in_metadata) {
            if (key_start == NULL) {
                key_start = line;
            } else if (value_start == NULL) {
                value_start = line;
            } else {
                strncat(value_start, line, MAX_VALUE_LENGTH - strlen(value_start) - 1);
                strncat(value_start, "\n", MAX_VALUE_LENGTH - strlen(value_start) - 1);
                in_metadata = 0;
            }
        } else {
            if (strncmp(line, "---", 3) == 0) {
                in_metadata = 1;
                strncpy(metadata.key, key_start, MAX_KEY_LENGTH - 1);
                metadata.key[MAX_KEY_LENGTH - 1] = '\0';
                strncpy(metadata.value, value_start, MAX_VALUE_LENGTH - 1);
                metadata.value[MAX_VALUE_LENGTH - 1] = '\0';
                printf("Metadata: %s = %s\n", metadata.key, metadata.value);
                key_start = NULL;
                value_start = NULL;
            } else if (key_start == NULL) {
                key_start = line;
            } else if (value_start == NULL) {
                value_start = line;
            }
        }
    }

    fclose(input_file);
    return 0;
}