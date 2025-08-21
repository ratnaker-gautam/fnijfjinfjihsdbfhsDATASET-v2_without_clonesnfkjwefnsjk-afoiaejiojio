//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_KEY_LEN 100
#define MAX_VALUE_LEN 1000

// Define a structure for each token
typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} token_t;

// Function to extract metadata from a file
void extract_metadata(FILE *file, token_t tokens[]) {
    char line[MAX_VALUE_LEN];
    char *token;
    int num_tokens = 0;

    // Loop through each line in the file
    while (fgets(line, MAX_VALUE_LEN, file)!= NULL) {
        // Split the line into tokens
        token = strtok(line, ":");
        while (token!= NULL) {
            // Check if we have reached the maximum number of tokens
            if (num_tokens >= MAX_TOKENS) {
                break;
            }

            // Copy the token into the tokens array
            strcpy(tokens[num_tokens].key, token);
            token = strtok(NULL, ":");

            // Check if the value is empty or NULL
            if (token == NULL) {
                strcpy(tokens[num_tokens].value, "");
            } else {
                strcpy(tokens[num_tokens].value, token);
            }

            num_tokens++;
        }
    }
}

// Function to print the metadata
void print_metadata(token_t tokens[], int num_tokens) {
    int i;

    for (i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].key, tokens[i].value);
    }
}

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    token_t tokens[MAX_TOKENS];
    int num_tokens;

    // Check if the correct number of arguments were provided
    if (argc!= 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    // Open the metadata file
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open metadata file.\n");
        return 1;
    }

    // Extract the metadata from the file
    extract_metadata(file, tokens);
    num_tokens = num_tokens;

    // Print the metadata
    printf("Metadata:\n");
    print_metadata(tokens, num_tokens);

    // Close the metadata file
    fclose(file);

    return 0;
}