//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHIFT 4
#define MAX_FILENAME 100
#define BUFFER_SIZE 256

void encrypt_decrypt(char *input, char *output) {
    int i = 0;
    while (input[i] != '\0') {
        // Shift character by defined SHIFT
        output[i] = input[i] + SHIFT;
        i++;
    }
    output[i] = '\0'; // Null terminate the output string
}

void display_art() {
    printf("===================================\n");
    printf("    C File Encryptor Program\n");
    printf("       By Creative Coders\n");
    printf("===================================\n\n");
    printf("Instructions:\n");
    printf("- This program encrypts a text file using a simple character shifting method.\n");
    printf("===================================\n");
}

void clear_buffer() {
    while (getchar() != '\n'); // Flush the input buffer
}

int main() {
    char input_filename[MAX_FILENAME];
    char output_filename[MAX_FILENAME];
    FILE *input_file, *output_file;
    
    display_art();

    // Get input file name from user
    printf("Enter the name of the file to encrypt: ");
    fgets(input_filename, MAX_FILENAME, stdin);
    strtok(input_filename, "\n"); // Remove newline character

    // Open the input file
    input_file = fopen(input_filename, "r");
    
    if (input_file == NULL) {
        printf("Error: Could not open file '%s' for reading.\n", input_filename);
        return 1;
    }

    // Prepare output file name
    snprintf(output_filename, MAX_FILENAME, "%s.enc", input_filename);

    // Open the output file
    output_file = fopen(output_filename, "w");
    
    if (output_file == NULL) {
        printf("Error: Could not open file '%s' for writing.\n", output_filename);
        fclose(input_file);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    char encrypted_buffer[BUFFER_SIZE];

    // Encrypt each line of the input file
    while (fgets(buffer, BUFFER_SIZE, input_file) != NULL) {
        encrypt_decrypt(buffer, encrypted_buffer);
        fprintf(output_file, "%s", encrypted_buffer);
    }

    printf("Encryption complete! The encrypted file is '%s'.\n", output_filename);
    
    // Close the files
    fclose(input_file);
    fclose(output_file);

    // Output artistic "thank you" message
    printf("\n\nThank you for using the C File Encryptor program!\n");
    printf("===================================\n");
    printf("     Stay safe, Stay secure!\n");
    printf("===================================\n");
    
    return 0;
}