//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_SIZE 26
#define BUFFER_SIZE 100

void encryptMessage(char *message, int key);
void decryptMessage(char *message, int key);
void printMessage(char *message);

int main() {
    char inputMessage[BUFFER_SIZE];
    char encryptedMessage[BUFFER_SIZE];
    char decryptedMessage[BUFFER_SIZE];
    int key;

    printf("Welcome to Retro Cipher!\n");
    printf("Enter a message to encrypt (max. %d characters): ", BUFFER_SIZE);
    fgets(inputMessage, BUFFER_SIZE, stdin);
    inputMessage[strcspn(inputMessage, "\n")] = '\0';

    key = rand() % KEY_SIZE;

    printf("\nYour key is: %d\n", key);
    encryptMessage(inputMessage, key);
    printf("\nEncrypted message: ");
    printMessage(encryptedMessage);

    strcpy(decryptedMessage, encryptedMessage);
    decryptMessage(decryptedMessage, key);
    printf("\nDecrypted message: ");
    printMessage(decryptedMessage);

    return 0;
}

void encryptMessage(char *message, int key) {
    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (char) (((int)message[i] + key - 97) % 26 + 97);
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (char) (((int)message[i] + key - 65) % 26 + 65);
        }
    }
}

void decryptMessage(char *message, int key) {
    for (int i = 0; message[i] != '\0'; i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            message[i] = (char) (((int)message[i] - key + 26) % 26 + 97);
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            message[i] = (char) (((int)message[i] - key + 26) % 26 + 65);
        }
    }
}

void printMessage(char *message) {
    for (int i = 0; message[i] != '\0'; i++) {
        printf("%c", message[i]);
    }
    printf("\n");
}