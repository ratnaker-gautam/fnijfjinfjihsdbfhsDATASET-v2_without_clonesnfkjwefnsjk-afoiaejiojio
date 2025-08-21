//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    metadata_t metadata[MAX_LINE_LENGTH];
    int num_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;
        char *token = strtok(line, ":");
        while (token!= NULL) {
            if (num_metadata >= MAX_LINE_LENGTH) {
                printf("Too many metadata pairs on line %d\n", line_number);
                fclose(file);
                return 1;
            }
            strcpy(metadata[num_metadata].key, token);
            token = strtok(NULL, ":");
            if (token == NULL) {
                printf("Invalid metadata on line %d\n", line_number);
                fclose(file);
                return 1;
            }
            strcpy(metadata[num_metadata].value, token);
            num_metadata++;
            token = strtok(NULL, ":");
        }
    }

    fclose(file);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}