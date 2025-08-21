//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILENAME 256

// Function to calculate checksum
unsigned long calculate_checksum(FILE *file) {
    unsigned long checksum = 0;
    int ch;

    // Read each character from the file and sum it up
    while ((ch = fgetc(file)) != EOF) {
        checksum += ch;
    }

    return checksum;
}

// Function to prompt user for file input
void get_file_input(char *filename) {
    printf("Enter the filename to calculate checksum: ");
    fgets(filename, MAX_FILENAME, stdin);
    
    // Remove newline character at the end of the filename
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }
}

// Main function
int main() {
    char filename[MAX_FILENAME];
    FILE *file;
    unsigned long checksum;

    // Get filename from the user
    get_file_input(filename);

    // Open the file for reading
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Calculate the checksum
    checksum = calculate_checksum(file);
    
    // Close the file
    fclose(file);
    
    // Output the checksum
    printf("The checksum of the file '%s' is: %lu\n", filename, checksum);
    
    return EXIT_SUCCESS;
}