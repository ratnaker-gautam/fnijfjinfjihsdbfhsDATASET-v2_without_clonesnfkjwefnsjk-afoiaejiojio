//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 256
#define FILENAME "data.txt"

// Function Prototypes
void readFile(const char *filename);
void writeFile(const char *filename, const char *data);
void handleError(const char *msg);

int main() {
    // Buffer to hold user input
    char input[MAX_BUFFER];
    
    // Prompt user for input
    printf("Enter some data to write to the file (max %d characters): ", MAX_BUFFER);
    if(fgets(input, MAX_BUFFER, stdin) == NULL) {
        handleError("Failed to read input.");
    }

    // Remove newline character from the input string
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Write to file
    writeFile(FILENAME, input);

    // Now read from the file
    readFile(FILENAME);

    return 0;
}

/**
 * Writes data to the specified file.
 */
void writeFile(const char *filename, const char *data) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        handleError("Could not open file for writing.");
    }

    if (fputs(data, file) == EOF) {
        fclose(file);
        handleError("Failed to write data to file.");
    }

    if (fputs("\n", file) == EOF) {
        fclose(file);
        handleError("Failed to write newline to file.");
    }

    // Successfully written.
    printf("Data written to %s successfully!\n", filename);
    fclose(file);
}

/**
 * Reads data from the specified file and prints it to stdout.
 */
void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        handleError("Could not open file for reading.");
    }

    char buffer[MAX_BUFFER];
    printf("Contents of %s:\n", filename);
    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        printf("%s", buffer);
    }

    // Detect any errors that occurred during reading
    if (ferror(file)) {
        fclose(file);
        handleError("Error reading from file.");
    }

    fclose(file);
}

/**
 * Handles errors by printing the message and exiting the program.
 */
void handleError(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(EXIT_FAILURE);
}