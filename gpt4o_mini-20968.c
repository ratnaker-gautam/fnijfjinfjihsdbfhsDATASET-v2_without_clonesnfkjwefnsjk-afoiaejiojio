//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

void display_greeting() {
    printf("*****************************************\n");
    printf("*          Welcome to Checksum          *\n");
    printf("*          Peaceful Calculator           *\n");
    printf("*****************************************\n");
    printf("This program will compute the checksum of a specified file.\n");
    printf("The checksum is calculated by summing the ASCII values of each character.\n");
}

unsigned long calculate_checksum(FILE *file) {
    unsigned long checksum = 0;
    int c;

    // Read the file character by character.
    while ((c = fgetc(file)) != EOF) {
        checksum += (unsigned long)c; // Add the ASCII value of the character.
    }

    return checksum; // Return the computed checksum.
}

void display_checksum(const char *filename, unsigned long checksum) {
    printf("\nChecksum for file '%s': %lu\n", filename, checksum);
    printf("Thank you for using the peaceful checksum calculator!\n");
}

int main(int argc, char *argv[]) {
    // Display greeting message.
    display_greeting();
    
    // Check if the user provided a filename.
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        printf("Please provide a file to calculate its checksum.\n");
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    // Open the file in binary mode.
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Calculate the checksum.
    unsigned long checksum = calculate_checksum(file);
    
    // Close the file after processing.
    fclose(file);
    
    // Display the calculated checksum.
    display_checksum(filename, checksum);
    
    return EXIT_SUCCESS; // Indicating the program ended successfully.
}