//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of the metadata
#define MAX_METADATA_LEN 1024

// Function to extract the metadata from a file
char* extract_metadata(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }
    char* metadata = malloc(MAX_METADATA_LEN);
    if (metadata == NULL) {
        fclose(fp);
        return NULL;
    }
    char ch;
    int metadata_len = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (metadata_len >= MAX_METADATA_LEN) {
            break;
        }
        metadata[metadata_len++] = ch;
    }
    fclose(fp);
    metadata[metadata_len] = '\0';
    return metadata;
}

// Function to print the metadata
void print_metadata(char* metadata) {
    printf("Metadata:\n%s\n", metadata);
}

// Main function
int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    char* filename = argv[1];
    char* metadata = extract_metadata(filename);
    if (metadata!= NULL) {
        print_metadata(metadata);
        free(metadata);
    }
    return 0;
}