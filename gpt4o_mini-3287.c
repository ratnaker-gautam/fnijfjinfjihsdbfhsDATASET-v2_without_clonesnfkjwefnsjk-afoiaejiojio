//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_SIZE 256

// Function Prototypes
void handleError(const char *msg);
void readFromFile(const char *fileName);
void writeToFile(const char *fileName, const char *data);
void appendToFile(const char *fileName, const char *data);
void displayFileContent(const char *fileName);
void clearFile(const char *fileName);

// Error Handler Function
void handleError(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Read from file
void readFromFile(const char *fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        handleError("Failed to open file for reading");
    }
    
    char buffer[MAX_SIZE];
    printf("Contents of %s:\n", fileName);
    while (fgets(buffer, MAX_SIZE, file) != NULL) {
        printf("%s", buffer);
    }
    
    if (ferror(file)) {
        handleError("Error reading from file");
    }
    
    fclose(file);
}

// Write to file
void writeToFile(const char *fileName, const char *data) {
    FILE *file = fopen(fileName, "w");
    if (file == NULL) {
        handleError("Failed to open file for writing");
    }
    
    if (fprintf(file, "%s\n", data) < 0) {
        handleError("Error writing to file");
    }
    
    fclose(file);
}

// Append to file
void appendToFile(const char *fileName, const char *data) {
    FILE *file = fopen(fileName, "a");
    if (file == NULL) {
        handleError("Failed to open file for appending");
    }
    
    if (fprintf(file, "%s\n", data) < 0) {
        handleError("Error appending to file");
    }
    
    fclose(file);
}

// Display the contents of the file
void displayFileContent(const char *fileName) {
    printf("\nDisplaying the contents of '%s'\n", fileName);
    readFromFile(fileName);
}

// Clear the contents of the file
void clearFile(const char *fileName) {
    FILE *file = fopen(fileName, "w");
    if (file == NULL) {
        handleError("Failed to open file to clear contents");
    }
    // Simply opening in write mode will clear the contents
    fclose(file);
}

// Main Function
int main() {
    const char *filename = "example.txt";

    // Clear the file at the start
    clearFile(filename);
    
    // Write initial data to file
    writeToFile(filename, "Hello, World!");
    
    // Append more data
    appendToFile(filename, "Appending this line.");
    
    // Display content
    displayFileContent(filename);
    
    // More appending may be done
    appendToFile(filename, "Appending another line.");
    
    // Display content again
    displayFileContent(filename);
    
    // Error scenarios: Reading a non-existent file
    printf("\nTrying to read from a non-existent file:\n");
    readFromFile("non_existent_file.txt"); // This will cause an error
    
    // Simulate error handling in appending
    FILE *testFile = fopen("foo.txt", "r");
    if (testFile == NULL) {
        handleError("This is a simulated error for demonstration purposes");
    }
    
    // Closing testFile if opened (for correctness, although it won't reach here)
    fclose(testFile);

    return 0; // This won't be reached due to the simulated error above
}