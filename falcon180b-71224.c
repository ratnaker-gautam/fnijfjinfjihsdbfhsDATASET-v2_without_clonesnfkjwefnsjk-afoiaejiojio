//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

// Function to extract metadata from a given file
void extract_metadata(char *filename) {
    FILE *file;
    char ch;
    int token_count = 0;
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];

    // Open the file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    // Read the file and extract metadata
    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            // End of token reached, add it to the list
            tokens[token_count][strlen(tokens[token_count])] = '\0';
            token_count++;
        } else {
            // Append the character to the current token
            strncat(tokens[token_count], &ch, 1);
        }
    }

    // Close the file
    fclose(file);

    // Print the extracted metadata
    printf("Filename: %s\n", filename);
    printf("Tokens:\n");
    for (int i = 0; i < token_count; i++) {
        printf("%s\n", tokens[i]);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Extract metadata from the given file
    extract_metadata(argv[1]);

    return 0;
}