//GEMINI-pro DATASET v1.0 Category: Password management ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100
#define ENCRYPTION_KEY "HELLO_TURING"

// Function to encrypt a password using a simple XOR cipher
char *encrypt_password(char *password) {
    int password_length = strlen(password);
    char *encrypted_password = malloc(password_length + 1);

    for (int i = 0; i < password_length; i++) {
        encrypted_password[i] = password[i] ^ ENCRYPTION_KEY[i % strlen(ENCRYPTION_KEY)];
    }

    encrypted_password[password_length] = '\0';

    return encrypted_password;
}

// Function to decrypt a password using a simple XOR cipher
char *decrypt_password(char *encrypted_password) {
    int encrypted_password_length = strlen(encrypted_password);
    char *decrypted_password = malloc(encrypted_password_length + 1);

    for (int i = 0; i < encrypted_password_length; i++) {
        decrypted_password[i] = encrypted_password[i] ^ ENCRYPTION_KEY[i % strlen(ENCRYPTION_KEY)];
    }

    decrypted_password[encrypted_password_length] = '\0';

    return decrypted_password;
}

int main() {
    // Create an array of passwords
    char *passwords[MAX_PASSWORDS];

    // Initialize the array with some sample passwords
    passwords[0] = "password1";
    passwords[1] = "password2";
    passwords[2] = "password3";

    // Encrypt the passwords
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i] != NULL) {
            passwords[i] = encrypt_password(passwords[i]);
        }
    }

    // Store the encrypted passwords in a file
    FILE *file = fopen("passwords.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        exit(1);
    }

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i] != NULL) {
            fprintf(file, "%s\n", passwords[i]);
        }
    }

    fclose(file);

    // Load the encrypted passwords from the file
    char *encrypted_passwords[MAX_PASSWORDS];
    int num_encrypted_passwords = 0;

    file = fopen("passwords.txt", "r");
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        exit(1);
    }

    while (fscanf(file, "%s", encrypted_passwords[num_encrypted_passwords]) != EOF) {
        num_encrypted_passwords++;
    }

    fclose(file);

    // Decrypt the passwords
    for (int i = 0; i < num_encrypted_passwords; i++) {
        encrypted_passwords[i] = decrypt_password(encrypted_passwords[i]);
    }

    // Print the decrypted passwords
    for (int i = 0; i < num_encrypted_passwords; i++) {
        printf("%s\n", encrypted_passwords[i]);
    }

    return 0;
}