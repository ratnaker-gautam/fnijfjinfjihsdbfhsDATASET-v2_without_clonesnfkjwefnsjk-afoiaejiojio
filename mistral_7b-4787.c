//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

// Function to encrypt a message using Caesar cipher with key 3
char* encryptMessage(char* message) {
    int i;
    for(i = 0; message[i] != '\0'; i++) {
        if(message[i] >= 'a' && message[i] <= 'z') {
            if(message[i] + 3 > 'z')
                message[i] -= 23;
            else
                message[i] += 3;
        } else if(message[i] >= 'A' && message[i] <= 'Z') {
            if(message[i] + 3 > 'Z')
                message[i] -= 23;
            else
                message[i] += 3;
        }
    }
    return message;
}

// Function to decrypt a message encrypted with Caesar cipher with key 3
char* decryptMessage(char* message) {
    int i;
    for(i = 0; message[i] != '\0'; i++) {
        if(message[i] >= 'a' && message[i] <= 'z') {
            if(message[i] - 3 < 'a')
                message[i] += 23;
            else
                message[i] -= 3;
        } else if(message[i] >= 'A' && message[i] <= 'Z') {
            if(message[i] - 3 < 'A')
                message[i] += 23;
            else
                message[i] -= 3;
        }
    }
    return message;
}

// Function to print a romantic message
void printRomanticMessage(char* message) {
    printf("\n%s\n", message);
    printf("Your love letters are encrypted with the depth of my feelings.\n");
}

int main() {
    char message[MAX_LEN];
    char encryptedMessage[MAX_LEN];
    char decryptedMessage[MAX_LEN];

    printf("Enter a romantic message to encrypt: ");
    fgets(message, MAX_LEN, stdin);

    encryptMessage(message); // Encrypt the message

    strcpy(decryptedMessage, message); // Save the original message for decryption

    printRomanticMessage(message); // Print the encrypted message

    decryptMessage(encryptedMessage); // Decrypt the message

    printRomanticMessage(decryptedMessage); // Print the decrypted message

    return 0;
}