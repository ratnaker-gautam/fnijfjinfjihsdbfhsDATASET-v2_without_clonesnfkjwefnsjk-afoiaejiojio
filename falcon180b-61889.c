//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to extract metadata from a given string
void extract_metadata(char* input_string) {
    int i, j, k;
    char* token;
    char* metadata_key = "metadata";
    char* metadata_value;

    // Search for the metadata key in the input string
    i = 0;
    while ((token = strtok(input_string, " "))!= NULL) {
        if (strcmp(token, metadata_key) == 0) {
            break;
        }
        i++;
    }
    if (token == NULL) {
        printf("Metadata not found!\n");
        return;
    }

    // Extract the metadata value from the input string
    j = i + strlen(metadata_key) + 1;
    metadata_value = (char*) malloc((strlen(input_string) - j + 1) * sizeof(char));
    strncpy(metadata_value, input_string + j, strlen(input_string) - j);
    metadata_value[strlen(input_string) - j] = '\0';

    // Print the extracted metadata
    printf("Metadata key: %s\n", metadata_key);
    printf("Metadata value: %s\n", metadata_value);

    free(metadata_value);
}

int main() {
    char input_string[1000];

    // Get input string from user
    printf("Enter input string: ");
    fgets(input_string, sizeof(input_string), stdin);

    // Extract metadata from input string
    extract_metadata(input_string);

    return 0;
}