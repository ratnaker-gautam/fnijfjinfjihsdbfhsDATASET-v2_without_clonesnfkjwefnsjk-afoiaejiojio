//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX 1000000
#define BASE 31
#define PUBLIC_KEY_SIZE 1000000
#define PRIVATE_KEY_SIZE 1000000

// Function to generate public and private keys
void generate_keys(int* public_key, int* private_key) {
    int i;
    srand(time(NULL));
    for(i=0;i<MAX;i++) {
        public_key[i] = rand()%BASE;
        private_key[i] = rand()%BASE;
    }
}

// Function to encrypt the message using public key
void encrypt(int* message, int* public_key, int* encrypted_message) {
    int i;
    for(i=0;i<MAX;i++) {
        encrypted_message[i] = (message[i] + public_key[i])%BASE;
    }
}

// Function to decrypt the message using private key
void decrypt(int* encrypted_message, int* private_key, int* decrypted_message) {
    int i;
    for(i=0;i<MAX;i++) {
        decrypted_message[i] = (encrypted_message[i] - private_key[i] + BASE)%BASE;
    }
}

// Function to display the message
void display_message(int* message) {
    int i;
    for(i=0;i<MAX;i++) {
        printf("%c", message[i] + 'a');
    }
    printf("\n");
}

int main() {
    int public_key[PUBLIC_KEY_SIZE], private_key[PRIVATE_KEY_SIZE], message[MAX], encrypted_message[MAX], decrypted_message[MAX];
    int i;

    // Generate public and private keys
    generate_keys(public_key, private_key);

    // Encrypt the message using public key
    printf("Enter the message to be encrypted:\n");
    scanf("%s", message);
    encrypt(message, public_key, encrypted_message);

    // Display the encrypted message
    printf("Encrypted message:\n");
    display_message(encrypted_message);

    // Decrypt the message using private key
    decrypt(encrypted_message, private_key, decrypted_message);

    // Display the decrypted message
    printf("Decrypted message:\n");
    display_message(decrypted_message);

    return 0;
}