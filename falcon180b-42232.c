//Falcon-180B DATASET v1.0 Category: Error handling ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to print a happy message
void print_happy_message() {
    printf("You are an amazing programmer! Keep up the great work!\n");
}

// Function to handle errors
void handle_error(const char* message) {
    fprintf(stderr, "Oh no! An error occurred: %s\n", message);
    exit(1);
}

// Function to read a file
void read_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        handle_error("Failed to open file");
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        printf("%s", buffer);
    }

    fclose(file);
}

// Function to write to a file
void write_file(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        handle_error("Failed to open file");
    }

    printf("Enter some text to write to the file:\n");
    char input[1024];
    fgets(input, sizeof(input), stdin);

    fprintf(file, "%s", input);

    fclose(file);
}

int main() {
    printf("Welcome to the happy C program!\n");

    // Example usage of read_file()
    read_file("example.txt");

    // Example usage of write_file()
    write_file("output.txt");

    return 0;
}