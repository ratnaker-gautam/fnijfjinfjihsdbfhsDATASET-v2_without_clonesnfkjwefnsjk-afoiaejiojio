//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: medieval
// The Cryptography of the Round Table
#include <stdio.h>
#include <string.h>

#define MAX_KEY_LENGTH 16
#define MAX_MESSAGE_LENGTH 100

void generate_key(char* key, int key_length) {
    // Generate a random key of the given length
    for (int i = 0; i < key_length; i++) {
        key[i] = rand() % 26 + 'A';
    }
    key[key_length] = '\0';
}

void encrypt(char* message, char* key, char* encrypted_message) {
    // Encrypt the message using the given key
    int message_length = strlen(message);
    int key_length = strlen(key);
    for (int i = 0; i < message_length; i++) {
        encrypted_message[i] = (message[i] - 'A' + key[i % key_length] - 'A') % 26 + 'A';
    }
    encrypted_message[message_length] = '\0';
}

void decrypt(char* encrypted_message, char* key, char* decrypted_message) {
    // Decrypt the message using the given key
    int encrypted_message_length = strlen(encrypted_message);
    int key_length = strlen(key);
    for (int i = 0; i < encrypted_message_length; i++) {
        decrypted_message[i] = (encrypted_message[i] - 'A' + key[i % key_length] - 'A' + 26) % 26 + 'A';
    }
    decrypted_message[encrypted_message_length] = '\0';
}

int main() {
    // Define the message and key
    char message[MAX_MESSAGE_LENGTH] = "The Round Table meets at dawn. ";
    char key[MAX_KEY_LENGTH] = "Excalibur";

    // Generate a key if none is provided
    if (strlen(key) == 0) {
        generate_key(key, MAX_KEY_LENGTH);
    }

    // Encrypt the message
    char encrypted_message[MAX_MESSAGE_LENGTH] = "";
    encrypt(message, key, encrypted_message);

    // Print the encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt the message
    char decrypted_message[MAX_MESSAGE_LENGTH] = "";
    decrypt(encrypted_message, key, decrypted_message);

    // Print the decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}