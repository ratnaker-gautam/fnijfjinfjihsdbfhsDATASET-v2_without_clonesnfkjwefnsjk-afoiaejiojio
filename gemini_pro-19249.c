//GEMINI-pro DATASET v1.0 Category: File handling ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a file and count the number of words in it
int countWords(char *filename) {
    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Initialize the word count to 0
    int wordCount = 0;

    // Read the file character by character
    char c;
    while ((c = fgetc(file)) != EOF) {
        // If the character is a space or a newline, increment the word count
        if (c == ' ' || c == '\n') {
            wordCount++;
        }
    }

    // Close the file
    fclose(file);

    // Return the word count
    return wordCount;
}

// Function to read a file and count the number of lines in it
int countLines(char *filename) {
    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Initialize the line count to 0
    int lineCount = 0;

    // Read the file line by line
    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Increment the line count
        lineCount++;
    }

    // Close the file
    fclose(file);

    // Return the line count
    return lineCount;
}

// Function to read a file and count the number of characters in it
int countChars(char *filename) {
    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Initialize the character count to 0
    int charCount = 0;

    // Read the file character by character
    char c;
    while ((c = fgetc(file)) != EOF) {
        // Increment the character count
        charCount++;
    }

    // Close the file
    fclose(file);

    // Return the character count
    return charCount;
}

// Function to read a file and print its contents to the console
void printFile(char *filename) {
    // Open the file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read the file character by character
    char c;
    while ((c = fgetc(file)) != EOF) {
        // Print the character to the console
        printf("%c", c);
    }

    // Close the file
    fclose(file);
}

// Function to create a new file and write a string to it
void writeFile(char *filename, char *string) {
    // Open the file for writing
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the string to the file
    fprintf(file, "%s", string);

    // Close the file
    fclose(file);
}

// Function to append a string to an existing file
void appendFile(char *filename, char *string) {
    // Open the file for appending
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the string to the file
    fprintf(file, "%s", string);

    // Close the file
    fclose(file);
}

// Function to copy the contents of one file to another
void copyFile(char *srcFilename, char *destFilename) {
    // Open the source file for reading
    FILE *srcFile = fopen(srcFilename, "r");
    if (srcFile == NULL) {
        perror("Error opening source file");
        return;
    }

    // Open the destination file for writing
    FILE *destFile = fopen(destFilename, "w");
    if (destFile == NULL) {
        perror("Error opening destination file");
        fclose(srcFile);
        return;
    }

    // Copy the contents of the source file to the destination file
    char c;
    while ((c = fgetc(srcFile)) != EOF) {
        fputc(c, destFile);
    }

    // Close the files
    fclose(srcFile);
    fclose(destFile);
}

// Function to delete a file
void deleteFile(char *filename) {
    // Delete the file
    if (remove(filename) == 0) {
        printf("File deleted successfully\n");
    } else {
        perror("Error deleting file");
    }
}

// Main function
int main() {
    // Create a new file
    writeFile("test.txt", "Hello, world!\n");

    // Append to the file
    appendFile("test.txt", "This is a test.\n");

    // Copy the file to a new file
    copyFile("test.txt", "test2.txt");

    // Print the contents of the file to the console
    printFile("test.txt");

    // Count the number of words in the file
    int wordCount = countWords("test.txt");
    printf("Word count: %d\n", wordCount);

    // Count the number of lines in the file
    int lineCount = countLines("test.txt");
    printf("Line count: %d\n", lineCount);

    // Count the number of characters in the file
    int charCount = countChars("test.txt");
    printf("Character count: %d\n", charCount);

    // Delete the file
    deleteFile("test.txt");

    return 0;
}