//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 64

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *token;
    int num_tokens;
    metadata_t metadata[MAX_TOKENS];
    int num_metadata = 0;

    // Open the input file
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open input file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        // Parse the line into tokens
        token = strtok(line, " ");
        num_tokens = 0;
        while (token!= NULL) {
            if (num_tokens >= MAX_TOKENS) {
                break;
            }
            if (strlen(token) >= MAX_TOKEN_LEN) {
                fprintf(stderr, "Warning: token '%s' truncated.\n", token);
            }
            metadata[num_tokens].name = strdup(token);
            metadata[num_tokens].value = NULL;
            num_tokens++;
            token = strtok(NULL, " ");
        }

        // Add the metadata to the list
        if (num_tokens > 0) {
            num_metadata++;
        }
    }

    // Close the input file
    fclose(fp);

    // Print the metadata
    for (int i = 0; i < num_metadata; i++) {
        printf("Name: %s\n", metadata[i].name);
        printf("Value: %s\n\n", metadata[i].value? metadata[i].value : "");
    }

    // Free the metadata
    for (int i = 0; i < num_metadata; i++) {
        free(metadata[i].name);
        if (metadata[i].value!= NULL) {
            free(metadata[i].value);
        }
    }

    return 0;
}