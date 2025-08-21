//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000

// Function to encrypt the message using Caesar cipher
void encrypt(char *message, int key)
{
    int i;
    for (i = 0; message[i]!= '\0'; i++)
    {
        if (isalpha(message[i]))
        {
            if (isupper(message[i]))
            {
                message[i] = (message[i] - 65 + key) % 26 + 65;
            }
            else
            {
                message[i] = (message[i] - 97 + key) % 26 + 97;
            }
        }
    }
}

// Function to decrypt the message using Caesar cipher
void decrypt(char *message, int key)
{
    int i;
    for (i = 0; message[i]!= '\0'; i++)
    {
        if (isalpha(message[i]))
        {
            if (isupper(message[i]))
            {
                message[i] = (message[i] - 65 - key + 26) % 26 + 65;
            }
            else
            {
                message[i] = (message[i] - 97 - key + 26) % 26 + 97;
            }
        }
    }
}

// Function to generate a random key
void generate_key(char *key)
{
    int i;
    for (i = 0; i < MAX_KEY_LENGTH; i++)
    {
        key[i] = rand() % 26 + 65;
    }
    key[MAX_KEY_LENGTH - 1] = '\0';
}

int main()
{
    char message[MAX_MESSAGE_LENGTH] = {0};
    char key[MAX_KEY_LENGTH] = {0};

    // Get the message from the user
    printf("Enter the message to encrypt/decrypt: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);

    // Remove the newline character from the end of the message
    message[strcspn(message, "\n")] = '\0';

    // Generate a random key
    generate_key(key);

    // Encrypt the message
    encrypt(message, atoi(key));

    // Display the encrypted message
    printf("Encrypted message: %s\n", message);

    // Decrypt the message
    decrypt(message, atoi(key));

    // Display the decrypted message
    printf("Decrypted message: %s\n", message);

    return 0;
}