//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MSG_SIZE 256

// Define a struct to hold the message and key
typedef struct {
    char message[MSG_SIZE];
    char key[KEY_SIZE];
} msg_key_t;

// Function to encrypt the message
void encrypt(msg_key_t *msg, char *key) {
    int i, j, k;
    char temp[MSG_SIZE];

    // Initialize the encryption key
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }

    // Encrypt the message
    for (i = 0; i < MSG_SIZE; i++) {
        temp[i] = msg->message[i];
        for (j = 0; j < KEY_SIZE; j++) {
            k = (int)temp[i] + (int)key[j];
            temp[i] = k % 26 + 'a';
        }
        msg->message[i] = temp[i];
    }
}

// Function to decrypt the message
void decrypt(msg_key_t *msg, char *key) {
    int i, j, k;
    char temp[MSG_SIZE];

    // Initialize the decryption key
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }

    // Decrypt the message
    for (i = 0; i < MSG_SIZE; i++) {
        temp[i] = msg->message[i];
        for (j = 0; j < KEY_SIZE; j++) {
            k = (int)temp[i] - (int)key[j];
            temp[i] = k % 26 + 'a';
        }
        msg->message[i] = temp[i];
    }
}

int main() {
    msg_key_t msg;
    char key[KEY_SIZE];

    // Get the message from the user
    printf("Enter a message: ");
    fgets(msg.message, MSG_SIZE, stdin);

    // Get the encryption key from the user
    printf("Enter an encryption key: ");
    fgets(key, KEY_SIZE, stdin);

    // Encrypt the message
    encrypt(&msg, key);

    // Print the encrypted message
    printf("Encrypted message: ");
    for (int i = 0; i < MSG_SIZE; i++) {
        printf("%c", msg.message[i]);
    }
    printf("\n");

    // Decrypt the message
    decrypt(&msg, key);

    // Print the decrypted message
    printf("Decrypted message: ");
    for (int i = 0; i < MSG_SIZE; i++) {
        printf("%c", msg.message[i]);
    }
    printf("\n");

    return 0;
}