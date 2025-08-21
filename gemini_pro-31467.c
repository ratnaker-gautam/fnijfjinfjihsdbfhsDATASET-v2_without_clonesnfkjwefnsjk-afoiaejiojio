//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "abcdefgh"

void encrypt(char *str, char *key)
{
    int len = strlen(str);
    int key_len = strlen(key);
    int i, j;
    char temp;

    for (i = 0; i < len; i++)
    {
        j = i % key_len;
        temp = str[i];
        str[i] = str[i] ^ key[j];
        str[i] = str[i] + key[j];
        str[i] = str[i] ^ temp;
    }
}

void decrypt(char *str, char *key)
{
    int len = strlen(str);
    int key_len = strlen(key);
    int i, j;
    char temp;

    for (i = 0; i < len; i++)
    {
        j = i % key_len;
        temp = str[i];
        str[i] = str[i] ^ temp;
        str[i] = str[i] - key[j];
        str[i] = str[i] ^ key[j];
    }
}

int main()
{
    char str[] = "Hello World!";
    char key[] = "KEY";

    printf("Original string: %s\n", str);

    encrypt(str, key);

    printf("Encrypted string: %s\n", str);

    decrypt(str, key);

    printf("Decrypted string: %s\n", str);

    return 0;
}