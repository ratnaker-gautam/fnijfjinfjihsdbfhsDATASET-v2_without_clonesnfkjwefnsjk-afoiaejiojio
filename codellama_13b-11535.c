//Code Llama-13B DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
// Donald Knuth style metadata extractor
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256

struct Metadata {
    char name[MAX_STR_LEN];
    char value[MAX_STR_LEN];
};

int main() {
    char input[MAX_STR_LEN];
    int i, j;
    struct Metadata metadata;

    // Read the input from the user
    printf("Enter a string with metadata: ");
    fgets(input, MAX_STR_LEN, stdin);

    // Initialize the metadata structure
    memset(&metadata, 0, sizeof(struct Metadata));

    // Extract the metadata
    for (i = 0; i < strlen(input); i++) {
        if (input[i] == '<') {
            // Found the start of a metadata tag
            j = i + 1;
            while (input[j] != '>') {
                metadata.name[j - i - 1] = input[j];
                j++;
            }
            metadata.name[j - i - 1] = '\0';
            i = j;
        } else if (input[i] == ':') {
            // Found the start of a metadata value
            j = i + 1;
            while (input[j] != ';') {
                metadata.value[j - i - 1] = input[j];
                j++;
            }
            metadata.value[j - i - 1] = '\0';
            i = j;
        }
    }

    // Print the extracted metadata
    printf("Metadata: %s\n", metadata.name);
    printf("Value: %s\n", metadata.value);

    return 0;
}