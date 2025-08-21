//Falcon-180B DATASET v1.0 Category: Encryption ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//define the key for encryption
#define KEY "mysecretkey"

//function to encrypt the message
void encrypt(char *message)
{
    int i, j, n = strlen(message);
    char key[20] = {0};
    strcpy(key, KEY);

    //pad the key with 'x' to match the length of the message
    int k = strlen(key);
    while (k < n)
    {
        strcat(key, "x");
        k++;
    }

    //encrypt the message
    for (i = 0; i < n; i++)
    {
        if (isalpha(message[i]))
        {
            if (isupper(message[i]))
            {
                message[i] = key[i % k] + 'A' - 'a';
            }
            else
            {
                message[i] = key[i % k] + 'a';
            }
        }
    }
}

//function to decrypt the message
void decrypt(char *message)
{
    int i, j, n = strlen(message);
    char key[20] = {0};
    strcpy(key, KEY);

    //pad the key with 'x' to match the length of the message
    int k = strlen(key);
    while (k < n)
    {
        strcat(key, "x");
        k++;
    }

    //decrypt the message
    for (i = 0; i < n; i++)
    {
        if (isalpha(message[i]))
        {
            if (isupper(message[i]))
            {
                message[i] = 'A' + (message[i] - key[i % k]) % 26;
            }
            else
            {
                message[i] = 'a' + (message[i] - key[i % k]) % 26;
            }
        }
    }
}

//main function
int main()
{
    char message[100] = "Hello, world!";
    printf("Original message: %s\n", message);
    encrypt(message);
    printf("Encrypted message: %s\n", message);
    decrypt(message);
    printf("Decrypted message: %s\n", message);
    return 0;
}