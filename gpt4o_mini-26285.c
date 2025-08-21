//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME 256
#define MAX_INPUT 1024

void handleError(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void createFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        handleError("Error opening file for writing");
    }

    char input[MAX_INPUT];

    printf("Enter text to write to the file (end with 'EOF'):\n");
    while (fgets(input, sizeof(input), stdin)) {
        if (strcmp(input, "EOF\n") == 0) {
            break;
        }
        if (fputs(input, file) == EOF) {
            fclose(file);
            handleError("Error writing to file");
        }
    }

    if (fclose(file) != 0) {
        handleError("Error closing the file");
    }

    printf("File '%s' created successfully!\n", filename);
}

void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        handleError("Error opening file for reading");
    }

    char buffer[MAX_INPUT];
    printf("Contents of '%s':\n", filename);
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }

    if (fclose(file) != 0) {
        handleError("Error closing the file");
    }
}

int main() {
    char filename[MAX_FILENAME];

    printf("Enter the name of the file to create: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        handleError("Error reading filename");
    }

    // Remove newline character
    filename[strcspn(filename, "\n")] = 0;

    createFile(filename);

    printf("Do you want to read the file? (yes/no): ");
    char response[MAX_INPUT];
    if (fgets(response, sizeof(response), stdin) == NULL) {
        handleError("Error reading response");
    }
    
    if (strncmp(response, "yes", 3) == 0) {
        readFile(filename);
    } else {
        printf("Exiting program without reading the file.\n");
    }

    return 0;
}