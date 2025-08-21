//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// List of reserved words
const char* reserved_words[] = {
    "if", "else", "while", "for", "int", "float", "double", "char",
    "void", "return"
};

// Number of reserved words
#define NUM_RESERVED 10

// Function to check if a string is equal to a reserved word
int is_reserved(const char* token) {
    for (int i = 0; i < NUM_RESERVED; i++) {
        if (strcmp(token, reserved_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    FILE* file;
    char line[1024];
    char* token;
    int line_number = 1;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " \t\r\n\v\f");
        while (token != NULL) {
            if (is_reserved(token)) {
                printf("Found reserved word: %s (line %d)\n", token, line_number);
                // Perform specific action for reserved word here
            } else {
                printf("Found token: %s (line %d)\n", token, line_number);
            }
            token = strtok(NULL, " \t\r\n\v\f");
        }
        line_number++;
    }

    fclose(file);
    return EXIT_SUCCESS;
}