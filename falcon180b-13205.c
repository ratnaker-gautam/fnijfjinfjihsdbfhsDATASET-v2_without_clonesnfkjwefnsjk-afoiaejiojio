//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// Function to generate a random string of specified length
void generate_random_string(char* str, int len) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        str[i] = chars[rand() % strlen(chars)];
    }
    str[len] = '\0';
}

// Function to encrypt a file
void encrypt_file(FILE* input_file, FILE* output_file, char* key) {
    char ch;
    char encrypted_ch;
    while ((ch = fgetc(input_file))!= EOF) {
        encrypted_ch = ch ^ key[0];
        for (int i = 1; i < strlen(key); i++) {
            encrypted_ch = encrypted_ch ^ key[i];
        }
        fputc(encrypted_ch, output_file);
    }
}

// Function to decrypt a file
void decrypt_file(FILE* input_file, FILE* output_file, char* key) {
    char ch;
    char decrypted_ch;
    while ((ch = fgetc(input_file))!= EOF) {
        decrypted_ch = ch ^ key[0];
        for (int i = 1; i < strlen(key); i++) {
            decrypted_ch = decrypted_ch ^ key[i];
        }
        fputc(decrypted_ch, output_file);
    }
}

int main() {
    FILE* input_file;
    FILE* output_file;
    char key[32];

    // Generate a random key
    generate_random_string(key, 32);

    // Open input file for reading
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Open output file for writing
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    // Prompt user for encryption or decryption
    char choice;
    printf("Enter 'E' to encrypt or 'D' to decrypt: ");
    scanf("%c", &choice);

    // Encrypt or decrypt file
    if (choice == 'E' || choice == 'e') {
        encrypt_file(input_file, output_file, key);
        printf("File encrypted successfully.\n");
    } else if (choice == 'D' || choice == 'd') {
        decrypt_file(input_file, output_file, key);
        printf("File decrypted successfully.\n");
    } else {
        printf("Invalid choice.\n");
    }

    // Close input and output files
    fclose(input_file);
    fclose(output_file);

    return 0;
}