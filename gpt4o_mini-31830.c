//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define FILENAME "example.txt"
#define BUFFER_SIZE 256

void handleError(const char *msg) {
    perror(msg); // Prints the error message along with the reason for failure
    exit(EXIT_FAILURE); // Exit the program with failure status
}

void writeFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        handleError("Failed to open file for writing");
    }

    const char *text = "Hello, this is a test for file handling in C.";
    if (fwrite(text, sizeof(char), strlen(text), fp) < strlen(text)) {
        fclose(fp);
        handleError("Failed to write to file");
    }

    if (fclose(fp) != 0) {
        handleError("Failed to close file after writing");
    }
}

void readFile(const char *filename) {
    char buffer[BUFFER_SIZE];
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        handleError("Failed to open file for reading");
    }

    printf("Content of %s:\n", filename);
    while (fgets(buffer, sizeof(buffer), fp)) {
        printf("%s", buffer);
    }

    if (ferror(fp)) {
        fclose(fp);
        handleError("Error reading from file");
    }
    
    if (fclose(fp) != 0) {
        handleError("Failed to close file after reading");
    }
}

void deleteFile(const char *filename) {
    if (remove(filename) != 0) {
        handleError("Failed to delete the file");
    }
    printf("File '%s' deleted successfully.\n", filename);
}

int main() {
    printf("File Handling Example in C\n");

    writeFile(FILENAME); // Writing to file
    readFile(FILENAME);  // Reading from file
    deleteFile(FILENAME); // Deleting the file

    printf("Exiting program successfully.\n");
    return 0; // Upon success, return zero
}