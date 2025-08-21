//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Define the encryption key
#define KEY 42

// Function to encrypt the file
void encrypt_file(FILE* input_file, FILE* output_file) {
    // Read a character from the input file
    int c;
    while ((c = fgetc(input_file))!= EOF) {
        // Encrypt the character using the key
        c ^= KEY;
        // Write the encrypted character to the output file
        fputc(c, output_file);
    }
}

// Function to decrypt the file
void decrypt_file(FILE* input_file, FILE* output_file) {
    // Read a character from the input file
    int c;
    while ((c = fgetc(input_file))!= EOF) {
        // Decrypt the character using the key
        c ^= KEY;
        // Write the decrypted character to the output file
        fputc(c, output_file);
    }
}

int main() {
    // Open the input and output files
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }
    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    // Encrypt the file
    encrypt_file(input_file, output_file);

    // Close the files
    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully!\n");

    return 0;
}