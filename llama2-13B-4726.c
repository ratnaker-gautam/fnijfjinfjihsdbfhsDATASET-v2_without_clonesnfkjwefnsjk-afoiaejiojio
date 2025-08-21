//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 256
#define MAX_LINE_LENGTH 1024

// Define a struct to represent a love letter
typedef struct love_letter {
    char name[MAX_NAME_LENGTH];
    char message[MAX_LINE_LENGTH];
} love_letter;

// Function to read a love letter from a file
love_letter read_love_letter(const char* file_name) {
    // Open the file in read mode
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read the name and message from the file
    char name[MAX_NAME_LENGTH];
    char message[MAX_LINE_LENGTH];
    fscanf(file, "%s %s", name, message);

    // Create a struct to hold the love letter
    love_letter letter;
    strcpy(letter.name, name);
    strcpy(letter.message, message);

    // Return the love letter
    return letter;
}

// Function to write a love letter to a file
void write_love_letter(const char* file_name, const love_letter letter) {
    // Open the file in write mode
    FILE* file = fopen(file_name, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the name and message to the file
    fprintf(file, "%s %s", letter.name, letter.message);

    // Close the file
    fclose(file);
}

int main() {
    // Read a love letter from a file
    love_letter letter = read_love_letter("love_letter.txt");

    // Print the name and message
    printf("Name: %s\nMessage: %s\n", letter.name, letter.message);

    // Write the love letter to a new file
    write_love_letter("new_love_letter.txt", letter);

    return 0;
}