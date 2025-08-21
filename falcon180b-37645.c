//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

typedef struct {
    char *key;
    char *value;
} Metadata;

void print_metadata(Metadata *metadata, int count) {
    printf("Metadata:\n");
    for (int i = 0; i < count; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *token;
    Metadata metadata[MAX_TOKENS];
    int count = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, " \t\n\r\f");

        while (token!= NULL) {
            if (count >= MAX_TOKENS) {
                printf("Error: Too many metadata tokens.\n");
                fclose(file);
                return 1;
            }

            metadata[count].key = token;
            token = strtok(NULL, " \t\n\r\f");

            if (token == NULL) {
                printf("Error: Missing value for metadata token.\n");
                fclose(file);
                return 1;
            }

            metadata[count].value = token;
            count++;

            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);
    print_metadata(metadata, count);

    return 0;
}