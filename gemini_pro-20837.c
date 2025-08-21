//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILE_SIZE 100

// Define the file system structure
typedef struct {
    char name[20];
    int size;
    char data[MAX_FILE_SIZE];
} File;

// Define the file system
File files[MAX_FILES];

// Define the current directory
char current_directory[20] = "/";

// Define the Romeo and Juliet functions
void romeo(char *file_name);
void juliet(char *file_name);

// Main function
int main() {
    // Create some files
    strcpy(files[0].name, "romeo.txt");
    files[0].size = 10;
    strcpy(files[0].data, "Romeo, Romeo! Wherefore art thou Romeo?");

    strcpy(files[1].name, "juliet.txt");
    files[1].size = 10;
    strcpy(files[1].data, "O Romeo, Romeo! Wherefore art thou Romeo?");

    // Print the welcome message
    printf("Welcome to the Romeo and Juliet file system!\n");

    // Prompt the user for input
    char input[20];
    while (1) {
        printf("> ");
        scanf("%s", input);

        // Parse the input
        if (strcmp(input, "romeo") == 0) {
            // Call the Romeo function
            romeo(input);
        } else if (strcmp(input, "juliet") == 0) {
            // Call the Juliet function
            juliet(input);
        } else if (strcmp(input, "quit") == 0) {
            // Quit the program
            break;
        } else {
            // Print an error message
            printf("Invalid input!\n");
        }
    }

    return 0;
}

// Romeo function
void romeo(char *file_name) {
    // Open the file
    File *file = fopen(file_name, "r");

    // Check if the file exists
    if (file == NULL) {
        printf("File not found!\n");
        return;
    }

    // Read the file data
    char data[MAX_FILE_SIZE];
    fread(data, 1, MAX_FILE_SIZE, file);

    // Print the file data
    printf("%s", data);

    // Close the file
    fclose(file);
}

// Juliet function
void juliet(char *file_name) {
    // Open the file
    File *file = fopen(file_name, "w");

    // Check if the file exists
    if (file == NULL) {
        printf("File not found!\n");
        return;
    }

    // Write the file data
    char data[MAX_FILE_SIZE];
    scanf("%s", data);
    fwrite(data, 1, MAX_FILE_SIZE, file);

    // Close the file
    fclose(file);
}