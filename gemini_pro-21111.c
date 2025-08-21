//GEMINI-pro DATASET v1.0 Category: File handling ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our trusty file pointer
FILE *fp;

// Function to open a file and check for errors
int openFile(char *filename) {
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        return -1;
    }
    return 0;
}

// Function to close the file
void closeFile() {
    fclose(fp);
}

// Function to read a line from the file
char *readLine() {
    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, fp);
    return line;
}

// Function to write a line to the file
void writeLine(char *line) {
    fputs(line, fp);
}

// Function to count the number of lines in the file
int countLines() {
    int count = 0;
    char *line;
    while ((line = readLine()) != NULL) {
        count++;
        free(line);
    }
    return count;
}

// Function to print the contents of the file
void printFile() {
    char *line;
    while ((line = readLine()) != NULL) {
        printf("%s", line);
        free(line);
    }
}

// Function to append a line to the file
void appendLine(char *line) {
    fseek(fp, 0, SEEK_END);
    fputs(line, fp);
}

// Function to replace a line in the file
void replaceLine(int lineNum, char *newLine) {
    int count = 0;
    char *line;
    while ((line = readLine()) != NULL) {
        count++;
        if (count == lineNum) {
            fseek(fp, -strlen(line), SEEK_CUR);
            fputs(newLine, fp);
            break;
        }
        free(line);
    }
}

// Function to delete a line from the file
void deleteLine(int lineNum) {
    int count = 0;
    char *line;
    while ((line = readLine()) != NULL) {
        count++;
        if (count == lineNum) {
            fseek(fp, -strlen(line), SEEK_CUR);
            fputs("", fp);
            break;
        }
        free(line);
    }
}

// Function to insert a line into the file
void insertLine(int lineNum, char *newLine) {
    int count = 0;
    char *line;
    while ((line = readLine()) != NULL) {
        count++;
        if (count == lineNum) {
            fseek(fp, -strlen(line), SEEK_CUR);
            fputs(newLine, fp);
            break;
        }
        free(line);
    }
}

// Main function
int main() {
    // Open the file
    if (openFile("test.txt") == -1) {
        return 1;
    }
    
    // Print the contents of the file
    printf("Contents of the file:\n");
    printFile();
    
    // Count the number of lines in the file
    int numLines = countLines();
    printf("Number of lines in the file: %d\n", numLines);
    
    // Append a line to the file
    appendLine("This is a new line\n");
    
    // Replace a line in the file
    replaceLine(3, "This is a replaced line\n");
    
    // Delete a line from the file
    deleteLine(2);
    
    // Insert a line into the file
    insertLine(1, "This is an inserted line\n");
    
    // Print the contents of the file again
    printf("\nContents of the file after modifications:\n");
    printFile();
    
    // Close the file
    closeFile();
    
    return 0;
}