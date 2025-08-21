//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: recursive
#include <stdio.h>
#include <string.h>

// Function to calculate the checksum
unsigned int calculate_checksum(char* data, int length) {
    // Initialize the checksum to 0
    unsigned int checksum = 0;

    // Loop through each byte in the data
    for (int i = 0; i < length; i++) {
        // Add the byte to the checksum
        checksum += data[i];
    }

    // Return the checksum
    return checksum;
}

// Function to print the checksum
void print_checksum(unsigned int checksum) {
    // Convert the checksum to hexadecimal
    char hex_checksum[9];
    sprintf(hex_checksum, "%08X", checksum);

    // Print the checksum
    printf("Checksum: %s\n", hex_checksum);
}

// Function to recursively calculate the checksum of a file
void calculate_file_checksum(FILE* file, int length) {
    // Read the data into a buffer
    char buffer[1024];
    fread(buffer, sizeof(char), length, file);

    // Calculate the checksum of the buffer
    unsigned int checksum = calculate_checksum(buffer, length);

    // Print the checksum
    print_checksum(checksum);
}

int main() {
    // Open the file
    FILE* file = fopen("example.txt", "rb");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Get the length of the file
    fseek(file, 0, SEEK_END);
    int length = ftell(file);

    // Calculate the checksum of the file
    calculate_file_checksum(file, length);

    // Close the file
    fclose(file);

    return 0;
}