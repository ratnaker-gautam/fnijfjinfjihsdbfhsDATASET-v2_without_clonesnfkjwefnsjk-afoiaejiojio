//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: genious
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
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }

    Metadata metadata;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        if (line[0] == '#') {
            if (sscanf(line, "#%64[^\n]", metadata.key) == 1) {
                metadata.value[0] = '\0';
                fprintf(output_file, "%s\n", metadata.key);
            }
        } else if (metadata.key[0]!= '\0') {
            strcat(metadata.value, line);
        }
    }

    if (metadata.key[0]!= '\0') {
        fprintf(output_file, "%s\n", metadata.key);
        fprintf(output_file, "%s\n", metadata.value);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}