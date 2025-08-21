//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    Metadata metadata;
    int in_metadata = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (in_metadata) {
            if ((token = strtok(line, ":"))!= NULL) {
                strcpy(metadata.key, token);
            } else {
                in_metadata = 0;
            }
        } else {
            if ((token = strtok(line, ":"))!= NULL && strcasecmp(token, "Metadata") == 0) {
                in_metadata = 1;
            }
        }
    }

    if (in_metadata) {
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    } else {
        printf("No metadata found.\n");
    }

    fclose(file);
    return 0;
}