//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 1024
#define MAX_MESSAGE_LENGTH 1024

int main()
{
    // Define key and message
    char key[MAX_KEY_LENGTH] = "secret_key_123";
    char message[MAX_MESSAGE_LENGTH] = "Hello, world!";

    // Encrypt message using the key
    char encrypted_message[MAX_MESSAGE_LENGTH];
    int key_index = 0;
    int message_index = 0;
    while (message_index < strlen(message))
    {
        if (isalpha(message[message_index]))
        {
            encrypted_message[message_index] = ((message[message_index] + key[key_index]) % 26) + 'A';
            key_index = (key_index + 1) % strlen(key);
        }
        else
        {
            encrypted_message[message_index] = message[message_index];
        }
        message_index++;
    }
    encrypted_message[strlen(message)] = '\0';

    // Print encrypted message
    printf("Encrypted message: %s\n", encrypted_message);

    // Decrypt message using the key
    char decrypted_message[MAX_MESSAGE_LENGTH];
    key_index = 0;
    message_index = 0;
    while (message_index < strlen(encrypted_message))
    {
        if (isalpha(encrypted_message[message_index]))
        {
            decrypted_message[message_index] = ((encrypted_message[message_index] - key[key_index]) % 26) + 'A';
            key_index = (key_index + 1) % strlen(key);
        }
        else
        {
            decrypted_message[message_index] = encrypted_message[message_index];
        }
        message_index++;
    }
    decrypted_message[strlen(encrypted_message)] = '\0';

    // Print decrypted message
    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}