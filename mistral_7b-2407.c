//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define SECRET_KEY 'L'

void encodeMessage(char *message) {
    int i = 0;
    while (message[i] != '\0') {
        message[i] = message[i] ^ SECRET_KEY;
        i++;
    }
}

void decodeMessage(char *message) {
    int i = 0;
    while (message[i] != '\0') {
        message[i] = message[i] ^ SECRET_KEY;
        i++;
    }
}

int main(void) {
    char encryptedMessage[MAX_STRING_LENGTH];
    char decryptedMessage[MAX_STRING_LENGTH];
    char message[MAX_STRING_LENGTH];

    printf("Enter your romantic message: ");
    fgets(message, MAX_STRING_LENGTH, stdin);
    message[strcspn(message, "\n")] = '\0';

    encodeMessage(message);

    printf("\nEncrypted message: %s\n", message);

    printf("Your message has been encrypted with the secret key 'L'.\n");
    printf("Now close your eyes and imagine me sending it to you.\n");
    printf("I'll wait here until you're ready.\n");
    printf("Press enter when you are ready to decrypt the message.\n");
    getchar();

    strcpy(encryptedMessage, message);
    decodeMessage(encryptedMessage);

    printf("\nDecrypted message: %s\n", decryptedMessage);

    printf("Our love message is decrypted! It reads: %s\n", decryptedMessage);

    return 0;
}