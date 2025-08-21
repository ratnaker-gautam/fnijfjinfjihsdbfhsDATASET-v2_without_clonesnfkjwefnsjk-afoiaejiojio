//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000 //Size of the array

//Function to generate a random key
void generate_key(int key[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        key[i] = rand() % 26 + 'a'; //Generating a random alphabet
    }
}

//Function to encrypt the message
void encrypt(char message[100], int key[SIZE]) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = message[i] + key[i % SIZE]; //Encrypting the message
        }
    }
}

//Function to decrypt the message
void decrypt(char message[100], int key[SIZE]) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = message[i] - key[i % SIZE] + 'a'; //Decrypting the message
        }
    }
}

//Main function
int main() {
    int key[SIZE]; //Array to store the key
    generate_key(key); //Generating the key

    char message[100];
    printf("Enter the message to encrypt: ");
    scanf("%s", message);

    encrypt(message, key); //Encrypting the message

    printf("Encrypted message: %s\n", message);

    decrypt(message, key); //Decrypting the message

    printf("Decrypted message: %s\n", message);

    return 0;
}