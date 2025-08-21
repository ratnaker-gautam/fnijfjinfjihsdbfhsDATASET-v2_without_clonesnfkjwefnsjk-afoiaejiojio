//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[1024];
    char *tokens[MAX_TOKENS];
    int num_tokens = 0;
    metadata_t metadata[MAX_TOKENS];

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_tokens = 0;
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                printf("Error: Too many tokens.\n");
                fclose(file);
                return 1;
            }
            tokens[num_tokens++] = token;
            token = strtok(NULL, " \t\r\n");
        }
        if (num_tokens >= 2) {
            metadata[num_tokens - 2].name = tokens[0];
            metadata[num_tokens - 2].value = tokens[1];
        }
    }

    fclose(file);

    printf("Metadata:\n");
    for (int i = 0; i < num_tokens; i += 2) {
        printf("%s: %s\n", metadata[i].name, metadata[i].value);
    }

    return 0;
}