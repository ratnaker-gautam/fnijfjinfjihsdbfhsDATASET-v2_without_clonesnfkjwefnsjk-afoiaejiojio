//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

// Function to search for a pattern in a text file
int search_file(const char* filename, const char* pattern) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Failed to open file '%s'\n", filename);
        return 1;
    }

    // Read the file line by line
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Convert the line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Search for the pattern in the line
        char* match = strstr(line, pattern);

        // If the pattern is found, print the line
        if (match!= NULL) {
            printf("Found pattern '%s' in line: %s\n", pattern, line);
        }
    }

    // Close the file
    fclose(file);
    return 0;
}

int main() {
    // Prompt the user for a pattern to search for
    printf("Enter a pattern to search for:\n");
    char pattern[MAX_LINE_LENGTH];
    fgets(pattern, MAX_LINE_LENGTH, stdin);

    // Remove the newline character from the pattern
    pattern[strcspn(pattern, "\n")] = '\0';

    // Prompt the user for a file to search in
    printf("Enter a file to search in:\n");
    char filename[MAX_LINE_LENGTH];
    fgets(filename, MAX_LINE_LENGTH, stdin);

    // Remove the newline character from the filename
    filename[strcspn(filename, "\n")] = '\0';

    // Search for the pattern in the file
    int result = search_file(filename, pattern);

    // Exit with an error code if the search failed
    if (result!= 0) {
        return result;
    }

    return 0;
}