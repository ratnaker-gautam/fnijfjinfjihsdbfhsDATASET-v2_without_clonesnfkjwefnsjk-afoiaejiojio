//GEMINI-pro DATASET v1.0 Category: Password management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare the structure of a password entry
typedef struct password_entry {
    char website[100];
    char username[100];
    char password[100];
} password_entry;

// Declare the array of password entries
password_entry passwords[100];

// Decrypt a password entry
void decrypt_password_entry(password_entry *entry, char *key) {
    int i;
    for (i = 0; i < strlen(entry->password); i++) {
        entry->password[i] ^= key[i % strlen(key)];
    }
}

// Encrypt a password entry
void encrypt_password_entry(password_entry *entry, char *key) {
    int i;
    for (i = 0; i < strlen(entry->password); i++) {
        entry->password[i] ^= key[i % strlen(key)];
    }
}

// Add a password entry to the array
void add_password_entry(char *website, char *username, char *password) {
    int i;
    for (i = 0; i < 100; i++) {
        if (passwords[i].website[0] == '\0') {
            strcpy(passwords[i].website, website);
            strcpy(passwords[i].username, username);
            strcpy(passwords[i].password, password);
            break;
        }
    }
}

// Print the array of password entries
void print_password_entries() {
    int i;
    for (i = 0; i < 100; i++) {
        if (passwords[i].website[0] != '\0') {
            printf("%s\t%s\t%s\n", passwords[i].website, passwords[i].username, passwords[i].password);
        }
    }
}

// Get a password entry from the array
password_entry *get_password_entry(char *website) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            return &passwords[i];
        }
    }
    return NULL;
}

// Delete a password entry from the array
void delete_password_entry(char *website) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            passwords[i].website[0] = '\0';
            passwords[i].username[0] = '\0';
            passwords[i].password[0] = '\0';
            break;
        }
    }
}

// Main function
int main() {
    // Declare the key used to encrypt and decrypt passwords
    char key[] = "my_secret_key";

    // Add some password entries to the array
    add_password_entry("facebook", "my_username", "my_password");
    add_password_entry("gmail", "my_username", "my_password");
    add_password_entry("amazon", "my_username", "my_password");

    // Print the array of password entries
    printf("Password Entries:\n");
    print_password_entries();

    // Get a password entry from the array
    password_entry *entry = get_password_entry("facebook");

    // Decrypt the password entry
    decrypt_password_entry(entry, key);

    // Print the decrypted password
    printf("Decrypted Password: %s\n", entry->password);

    // Encrypt the password entry
    encrypt_password_entry(entry, key);

    // Delete the password entry from the array
    delete_password_entry("facebook");

    // Print the array of password entries
    printf("Password Entries:\n");
    print_password_entries();

    return 0;
}