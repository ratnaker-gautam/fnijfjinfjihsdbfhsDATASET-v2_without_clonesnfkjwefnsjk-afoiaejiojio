//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to encrypt the message
void encrypt(char *message, int *encrypted) {
    int len = strlen(message);
    int shift = 1; // shift is 1 by default
    
    // Encrypt the message by shifting each character by 1 position
    for (int i = 0; i < len; i++) {
        encrypted[i] = (message[i] + shift) % 26; // shift the character by 1 position and wrap around if necessary
        shift = (shift + 1) % 26; // increment the shift by 1 and wrap around if necessary
    }
    
    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < len; i++) {
        printf("%c", encrypted[i] + 'a'); // convert encrypted character to ASCII value and add 'a' to convert to uppercase
    }
    printf("\n");
}

// Function to decrypt the encrypted message
void decrypt(char *message, int *decrypted) {
    int len = strlen(message);
    int shift = 1; // shift is 1 by default
    
    // Decrypt the message by shifting each character by 1 position
    for (int i = 0; i < len; i++) {
        decrypted[i] = (message[i] - shift) % 26; // subtract the shift from the encrypted character and wrap around if necessary
        shift = (shift - 1) % 26; // decrement the shift by 1 and wrap around if necessary
    }
    
    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < len; i++) {
        printf("%c", decrypted[i] + 'a'); // convert decrypted character to ASCII value and add 'a' to convert to uppercase
    }
    printf("\n");
}

int main() {
    char message[100];
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; // remove trailing newline character
    int encrypted[strlen(message)];
    encrypt(message, encrypted);
    int decrypted[strlen(message)];
    decrypt(message, decrypted);
    
    // Print the encrypted and decrypted messages
    printf("Encrypted message: ");
    for (int i = 0; i < strlen(message); i++) {
        printf("%c", encrypted[i] + 'a'); // convert encrypted character to ASCII value and add 'a' to convert to uppercase
    }
    printf("\n");
    printf("Decrypted message: ");
    for (int i = 0; i < strlen(message); i++) {
        printf("%c", decrypted[i] + 'a'); // convert decrypted character to ASCII value and add 'a' to convert to uppercase
    }
    printf("\n");
    
    return 0;
}