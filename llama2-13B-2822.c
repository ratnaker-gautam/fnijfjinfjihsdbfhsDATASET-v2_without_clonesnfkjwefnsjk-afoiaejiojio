//LLAMA2-13B DATASET v1.0 Category: Encryption ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 16
#define MESSAGE_SIZE 256

// Define a struct to hold the message and its encryption
typedef struct {
    char message[MESSAGE_SIZE];
    char key[KEY_SIZE];
} message_t;

// Function to generate a random key
void generate_key(message_t *msg) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        msg->key[i] = (char)rand() % 26 + 'A';
    }
}

// Function to encrypt the message
void encrypt(message_t *msg) {
    int i, j;
    char c, temp;

    // Loop through each character of the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        c = msg->message[i];

        // Shift the character by the key position
        for (j = 0; j < KEY_SIZE; j++) {
            temp = c;
            c = (c + msg->key[j]) % 26;
            msg->message[i] = temp;
        }
    }
}

// Function to decrypt the message
void decrypt(message_t *msg) {
    int i, j;
    char c, temp;

    // Loop through each character of the message
    for (i = 0; i < MESSAGE_SIZE; i++) {
        c = msg->message[i];

        // Shift the character by the key position in reverse
        for (j = KEY_SIZE - 1; j >= 0; j--) {
            temp = c;
            c = (c - msg->key[j]) % 26;
            msg->message[i] = temp;
        }
    }
}

int main() {
    message_t msg;
    generate_key(&msg);
    encrypt(&msg);
    decrypt(&msg);

    printf("Original message: %s\n", msg.message);
    printf("Encrypted message: %s\n", msg.message);
    printf("Decrypted message: %s\n", msg.message);

    return 0;
}