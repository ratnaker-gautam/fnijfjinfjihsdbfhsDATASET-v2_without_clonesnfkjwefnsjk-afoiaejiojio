//Falcon-180B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LEN 256
#define MAX_MSG_LEN 1024

// Function to encrypt message using Caesar cipher
void encrypt(char* msg, int key)
{
    int i, len;
    char* new_msg = malloc(strlen(msg) + 1);

    len = strlen(msg);
    for(i=0; i<len; i++)
    {
        if(isalpha(msg[i]))
        {
            if(isupper(msg[i]))
            {
                new_msg[i] = ((msg[i] - 'A' + key) % 26) + 'A';
            }
            else
            {
                new_msg[i] = ((msg[i] - 'a' + key) % 26) + 'a';
            }
        }
        else
        {
            new_msg[i] = msg[i];
        }
    }
    printf("Encrypted message: %s\n", new_msg);
    free(new_msg);
}

// Function to decrypt message using Caesar cipher
void decrypt(char* msg, int key)
{
    int i, len;
    char* new_msg = malloc(strlen(msg) + 1);

    len = strlen(msg);
    for(i=0; i<len; i++)
    {
        if(isalpha(msg[i]))
        {
            if(isupper(msg[i]))
            {
                new_msg[i] = ((msg[i] - 'A' - key + 26) % 26) + 'A';
            }
            else
            {
                new_msg[i] = ((msg[i] - 'a' - key + 26) % 26) + 'a';
            }
        }
        else
        {
            new_msg[i] = msg[i];
        }
    }
    printf("Decrypted message: %s\n", new_msg);
    free(new_msg);
}

// Function to generate a random key
void generate_key(char* key)
{
    int i;
    for(i=0; i<MAX_KEY_LEN; i++)
    {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_LEN] = '\0';
}

int main()
{
    char msg[MAX_MSG_LEN];
    char key[MAX_KEY_LEN];

    // Get message from user
    printf("Enter message to encrypt/decrypt: ");
    fgets(msg, MAX_MSG_LEN, stdin);

    // Generate random key
    generate_key(key);

    // Encrypt message
    encrypt(msg, atoi(key));

    // Decrypt message
    decrypt(msg, atoi(key));

    return 0;
}