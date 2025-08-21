//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100 // Maximum length for messages
#define PUBLIC_KEY_SIZE 8 // Size of the public key
#define PRIVATE_KEY_SIZE 8 // Size of the private key

// Function to generate a key pair
void generate_keys(char *public_key, char *private_key) {
    srand(time(NULL)); // Seed for randomness
    for (int i = 0; i < PUBLIC_KEY_SIZE; i++) {
        public_key[i] = 'A' + rand() % 26; // Generate random capital letters
    }
    for (int i = 0; i < PRIVATE_KEY_SIZE; i++) {
        private_key[i] = 'A' + rand() % 26; // Generate random capital letters
    }
    public_key[PUBLIC_KEY_SIZE] = '\0';
    private_key[PRIVATE_KEY_SIZE] = '\0';
}

// Function for encryption
void encrypt_message(const char *message, const char *key, char *cipher) {
    for (int i = 0; message[i] != '\0'; i++) {
        cipher[i] = message[i] + key[i % PUBLIC_KEY_SIZE]; // Simple encryption
    }
    cipher[strlen(message)] = '\0'; // Null terminate the string
}

// Function for decryption
void decrypt_message(const char *cipher, const char *key, char *plain) {
    for (int i = 0; cipher[i] != '\0'; i++) {
        plain[i] = cipher[i] - key[i % PRIVATE_KEY_SIZE]; // Decrypting
    }
    plain[strlen(cipher)] = '\0'; // Null terminate the string
}

// The heart and soul of our play
int main() {
    char public_key[PUBLIC_KEY_SIZE + 1];
    char private_key[PRIVATE_KEY_SIZE + 1];
    
    generate_keys(public_key, private_key); // Generating keys
    printf("Public Key (O Romeo, Romeo! Wherefore art thou Romeo?): %s\n", public_key);
    printf("Private Key (Parting is such sweet sorrow): %s\n", private_key);
    
    char message[MAX];
    printf("Enter your love message (Max %d characters): ", MAX - 1);
    fgets(message, MAX, stdin);
    message[strcspn(message, "\n")] = 0; // Remove newline
    
    char encrypted_message[MAX];
    encrypt_message(message, public_key, encrypted_message); // Encrypting
    printf("Encrypted Message: %s\n", encrypted_message);
    
    char decrypted_message[MAX];
    decrypt_message(encrypted_message, private_key, decrypted_message); // Decrypting
    printf("Decrypted Message (Thus with a kiss, I die): %s\n", decrypted_message);
    
    if (strcmp(message, decrypted_message) == 0) {
        printf("True love prevails as the messages match.\n");
    } else {
        printf("Alas! The messages do not match, a tragedy unfolds.\n");
    }

    return 0; // End of the tale
}