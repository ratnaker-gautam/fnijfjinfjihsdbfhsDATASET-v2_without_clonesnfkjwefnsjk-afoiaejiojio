//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global variables to store the key and the input file
unsigned char key[256];
FILE *input_file;

// Function to generate a random key
void generate_key() {
    for (int i = 0; i < 256; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt a single byte using the XOR operation
unsigned char encrypt_byte(unsigned char byte) {
    return byte ^ key[byte];
}

// Function to encrypt the entire input file
void encrypt_file() {
    // Read the input file byte by byte
    while (!feof(input_file)) {
        unsigned char byte;
        fread(&byte, sizeof(unsigned char), 1, input_file);

        // Encrypt the byte
        unsigned char encrypted_byte = encrypt_byte(byte);

        // Write the encrypted byte to the output file
        fwrite(&encrypted_byte, sizeof(unsigned char), 1, stdout);
    }
}

// Function to print a message to the user
void print_message(char *message) {
    printf("%s\n", message);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user provided the input file name
    if (argc < 2) {
        print_message("Please provide the input file name.");
        return 1;
    }

    // Open the input file
    input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        print_message("Could not open the input file.");
        return 1;
    }

    // Generate a random key
    generate_key();

    // Encrypt the input file
    encrypt_file();

    // Close the input file
    fclose(input_file);

    // Print a success message to the user
    print_message("File encrypted successfully.");

    return 0;
}