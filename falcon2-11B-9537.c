//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: romantic
#include <stdio.h>
#include <string.h>

// Function to create a new file
void createFile(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file!= NULL) {
        printf("File created successfully.\n");
        fclose(file);
    } else {
        printf("Error creating file.\n");
    }
}

// Function to read a file
void readFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file!= NULL) {
        char buffer[100];
        fgets(buffer, sizeof(buffer), file);
        printf("%s", buffer);
        fclose(file);
    } else {
        printf("Error reading file.\n");
    }
}

// Function to write to a file
void writeToFile(const char* filename, const char* data) {
    FILE* file = fopen(filename, "a");
    if (file!= NULL) {
        fprintf(file, "%s", data);
        fclose(file);
        printf("Data written successfully.\n");
    } else {
        printf("Error writing to file.\n");
    }
}

// Function to delete a file
void deleteFile(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file!= NULL) {
        fclose(file);
        unlink(filename);
        printf("File deleted successfully.\n");
    } else {
        printf("Error deleting file.\n");
    }
}

int main() {
    createFile("myfile.txt");
    readFile("myfile.txt");
    writeToFile("myfile.txt", "Hello World");
    deleteFile("myfile.txt");
    return 0;
}