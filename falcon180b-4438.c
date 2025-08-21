//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 80 // maximum size of message

// function to encrypt message using Caesar cipher
void encrypt(char message[], int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = ((int) message[i] + key - 65) % 26 + 65;
            } else {
                message[i] = ((int) message[i] + key - 97) % 26 + 97;
            }
        }
    }
}

// function to decrypt message using Caesar cipher
void decrypt(char message[], int key) {
    int i;
    for (i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            if (isupper(message[i])) {
                message[i] = ((int) message[i] - key - 65) % 26 + 65;
            } else {
                message[i] = ((int) message[i] - key - 97) % 26 + 97;
            }
        }
    }
}

// function to generate random key
int generate_key() {
    int key;
    srand(time(NULL));
    key = rand() % 26;
    return key;
}

int main() {
    char message[SIZE];
    int key;

    // prompt user for message
    printf("Enter your message: ");
    fgets(message, SIZE, stdin);

    // remove newline character from message
    message[strcspn(message, "\n")] = '\0';

    // generate random key
    key = generate_key();

    // encrypt message
    encrypt(message, key);

    // display encrypted message
    printf("Encrypted message: %s\n", message);

    // decrypt message
    decrypt(message, key);

    // display decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}