//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME 256
#define BUFFER_SIZE 1024

// Global variables for encryption key and file names
char encryption_key[256] = "post-apocalypse-key-42";
char input_file[MAX_FILENAME];
char output_file[MAX_FILENAME];

// Function to encrypt data using a simple XOR cipher
void encrypt_decrypt(FILE *source, FILE *dest) {
    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    size_t keyLength = strlen(encryption_key);
    
    while ((bytesRead = fread(buffer, sizeof(char), BUFFER_SIZE, source)) > 0) {
        for (size_t i = 0; i < bytesRead; i++) {
            buffer[i] ^= encryption_key[i % keyLength];  // XOR operation
        }
        fwrite(buffer, sizeof(char), bytesRead, dest);
    }
}

// Function to obtain input file name from the user
void get_input_file_name() {
    printf("In the shadows of the ruins, enter the name of the file to encrypt: ");
    fgets(input_file, MAX_FILENAME, stdin);
    input_file[strcspn(input_file, "\n")] = 0;  // Remove newline character
}

// Function to create an output file name based on input
void create_output_file_name() {
    snprintf(output_file, MAX_FILENAME, "%s.enc", input_file);
}

// Function to display success or failure messages
void display_message(int success) {
    if (success) {
        printf("The file has been successfully encrypted: %s\n", output_file);
    } else {
        printf("Failed to perform encryption. The storms have interrupted...\n");
    }
}

// Main execution function
int main() {
    // Initialize file pointers
    FILE *source_file;
    FILE *dest_file;

    // Get the input file name from the user
    get_input_file_name();
    
    // Create output file name
    create_output_file_name();

    // Open the source file for reading
    source_file = fopen(input_file, "rb");
    if (!source_file) {
        perror("Unable to open input file");
        return 1;  // Exit if file cannot be opened
    }

    // Open the destination file for writing
    dest_file = fopen(output_file, "wb");
    if (!dest_file) {
        fclose(source_file);  // Ensure source file is closed before exit
        perror("Unable to create output file");
        return 1;
    }

    // Start the encryption process
    encrypt_decrypt(source_file, dest_file);
    
    // Close the files
    fclose(source_file);
    fclose(dest_file);

    // Display success message
    display_message(1);
    return 0;  // End of the program
}