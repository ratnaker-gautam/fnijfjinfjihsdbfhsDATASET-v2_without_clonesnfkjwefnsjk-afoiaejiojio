//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_MESSAGE_LENGTH 1024

int main()
{
    char key[MAX_KEY_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH + 1];
    char decrypted_message[MAX_MESSAGE_LENGTH + 1];
    int key_length, message_length;

    printf("Enter the key (up to %d characters): ", MAX_KEY_LENGTH - 1);
    scanf("%s", key);
    key_length = strlen(key);

    printf("Enter the message (up to %d characters): ", MAX_MESSAGE_LENGTH - 1);
    scanf("%s", message);
    message_length = strlen(message);

    encrypt(key, key_length, message, message_length, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    decrypt(key, key_length, encrypted_message, message_length, decrypted_message);
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}

void encrypt(char key[], int key_length, char message[], int message_length, char encrypted_message[])
{
    int i, j;
    for (i = 0, j = 0; i < message_length; i++) {
        encrypted_message[j] = message[i] ^ key[i % key_length];
        j++;
    }
    encrypted_message[j] = '\0';
}

void decrypt(char key[], int key_length, char encrypted_message[], int encrypted_message_length, char decrypted_message[])
{
    int i, j;
    for (i = 0, j = 0; i < encrypted_message_length; i++) {
        decrypted_message[j] = encrypted_message[i] ^ key[i % key_length];
        j++;
    }
    decrypted_message[j] = '\0';
}