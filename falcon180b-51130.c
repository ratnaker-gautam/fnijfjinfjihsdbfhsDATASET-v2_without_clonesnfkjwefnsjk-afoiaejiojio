//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 50

// Token structure to hold extracted metadata
typedef struct {
    char *name;
    char *value;
} Token;

// Function to extract metadata from a string
void extractMetadata(char *input, Token *metadata) {
    char *token;
    char *delim = ": ";

    // Extract each metadata token
    for (int i = 0; i < MAX_TOKENS; i++) {
        metadata[i].name = NULL;
        metadata[i].value = NULL;
        token = strtok(input, delim);
        if (token == NULL) {
            break;
        }
        strncpy(metadata[i].name, token, MAX_TOKEN_LEN);
        metadata[i].value = strtok(NULL, delim);
        if (metadata[i].value == NULL) {
            metadata[i].value = "";
        }
        input = NULL;
    }
}

// Function to display extracted metadata
void displayMetadata(Token *metadata, int numTokens) {
    for (int i = 0; i < numTokens; i++) {
        printf("Name: %s\nValue: %s\n", metadata[i].name, metadata[i].value);
    }
}

// Main function to test the metadata extractor
int main() {
    char input[1000];
    Token metadata[MAX_TOKENS];

    // Test case 1: Extract metadata from a simple string
    strcpy(input, "Name: John Doe\nAge: 30\nGender: Male");
    extractMetadata(input, metadata);
    displayMetadata(metadata, 3);

    // Test case 2: Extract metadata from a more complex string
    strcpy(input, "Name: Jane Smith\nAge: 25\nGender: Female\nOccupation: Programmer\nSkills: C, C++, Java");
    extractMetadata(input, metadata);
    displayMetadata(metadata, 5);

    return 0;
}