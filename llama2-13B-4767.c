//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// Global variables
char filename[20];
char message[100];

int main() {
    // Program starts here!

    // Ask the user for the filename
    printf("Enter the filename (max 19 characters): ");
    fgets(filename, 20, stdin);

    // Check if the filename is valid
    if (filename[0] == '\0' || strlen(filename) > 19) {
        printf("Invalid filename. Please enter a valid filename (max 19 characters).\n");
        return 1;
    }

    // Open the file in read mode
    FILE *file = fopen(filename, "r");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error opening file %s. Please ensure the file exists and is accessible.\n", filename);
        return 2;
    }

    // Read the contents of the file
    char line[100];
    while (fgets(line, 100, file) != NULL) {
        // Print the line to the screen
        printf("%s\n", line);
    }

    // Close the file
    fclose(file);

    // Ask the user for a message
    printf("Enter a message (max 99 characters): ");
    fgets(message, 100, stdin);

    // Print the message on the screen
    printf("Your message: %s\n", message);

    // Wait for a key press
    getch();

    // Clean up and exit
    printf("Exiting...\n");
    return 0;
}

// Function to get a key press
void getch() {
    // Wait for a key press
    int c = getchar();

    // Check if the key pressed is a newline
    if (c == '\n') {
        // If it is, clear the screen and exit
        system("cls");
        exit(0);
    }
}