//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 256

// Function to generate a random key
void generate_key(char key[]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt the message using the key
void encrypt(char message[], char key[], char encrypted_message[]) {
    int i, j;
    for (i = 0, j = 0; message[i]!= '\0'; i++, j++) {
        encrypted_message[j] = message[i] ^ key[j % SIZE];
    }
    encrypted_message[i] = '\0';
}

// Function to decrypt the message using the key
void decrypt(char encrypted_message[], char key[], char decrypted_message[]) {
    int i, j;
    for (i = 0, j = 0; encrypted_message[i]!= '\0'; i++, j++) {
        decrypted_message[j] = encrypted_message[i] ^ key[j % SIZE];
    }
    decrypted_message[i] = '\0';
}

// Function to display the menu
void display_menu() {
    printf("C Cryptography Implementation\n");
    printf("1. Generate Key\n");
    printf("2. Encrypt Message\n");
    printf("3. Decrypt Message\n");
    printf("4. Exit\n");
}

// Main function
int main() {
    char key[SIZE];
    char message[1000];
    char encrypted_message[1000];
    char decrypted_message[1000];
    int choice;

    srand(time(NULL));
    generate_key(key);

    do {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Key generated: %s\n", key);
            break;
        case 2:
            printf("Enter message to encrypt: ");
            scanf("%s", message);
            encrypt(message, key, encrypted_message);
            printf("Encrypted message: %s\n", encrypted_message);
            break;
        case 3:
            printf("Enter encrypted message to decrypt: ");
            scanf("%s", encrypted_message);
            decrypt(encrypted_message, key, decrypted_message);
            printf("Decrypted message: %s\n", decrypted_message);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}