//Falcon-180B DATASET v1.0 Category: File handling ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function to read a line from a file
char* read_line(FILE* file) {
    char* line = malloc(MAX_LINE_LENGTH * sizeof(char));
    char* result = fgets(line, MAX_LINE_LENGTH, file);
    if (result == NULL) {
        printf("Error reading line from file.\n");
        exit(1);
    }
    return line;
}

// Function to write a string to a file
void write_string(FILE* file, char* string) {
    fprintf(file, "%s", string);
}

// Function to read a file and print its contents line by line
void print_file(FILE* file) {
    char* line = NULL;
    while ((line = read_line(file))!= NULL) {
        printf("%s", line);
    }
}

// Function to write a string to a file and append to it
void append_string(FILE* file, char* string) {
    fprintf(file, "%s", string);
}

int main() {
    FILE* file;
    char file_name[MAX_FILE_NAME_LENGTH];
    int choice;

    // Prompt user for file name
    printf("Enter the name of the file: ");
    scanf("%s", file_name);

    // Open file in read mode
    file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Prompt user for choice of operation
    printf("Choose an operation:\n1. Print the contents of the file\n2. Append a string to the file\n");
    scanf("%d", &choice);

    // Perform chosen operation
    switch (choice) {
        case 1:
            print_file(file);
            break;
        case 2:
            // Prompt user for string to append
            char string[MAX_LINE_LENGTH];
            printf("Enter the string to append: ");
            scanf("%s", string);
            append_string(file, string);
            break;
        default:
            printf("Invalid choice.\n");
            return 1;
    }

    // Close file
    fclose(file);

    return 0;
}