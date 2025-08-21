//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

int main()
{
    char plaintext[SIZE];
    char ciphertext[SIZE];
    char key[SIZE];
    int i, j, k;

    // Generate random key
    for (i = 0; i < SIZE; i++)
    {
        key[i] = rand() % 26 + 'a';
    }

    // Get plaintext from user
    printf("Enter plaintext: ");
    scanf("%s", plaintext);

    // Encrypt plaintext
    i = 0;
    for (j = 0; plaintext[j]!= '\0'; j++)
    {
        if (isalpha(plaintext[j]))
        {
            ciphertext[i] = key[(int) plaintext[j] - 97] ^ plaintext[j];
            i++;
        }
        else
        {
            ciphertext[i] = plaintext[j];
            i++;
        }
    }

    // Print encrypted text
    printf("Encrypted text: %s\n", ciphertext);

    // Decrypt ciphertext
    i = 0;
    for (j = 0; ciphertext[j]!= '\0'; j++)
    {
        if (isalpha(ciphertext[j]))
        {
            plaintext[i] = key[(int) ciphertext[j] - 97] ^ ciphertext[j];
            i++;
        }
        else
        {
            plaintext[i] = ciphertext[j];
            i++;
        }
    }

    // Print decrypted text
    printf("Decrypted text: %s\n", plaintext);

    return 0;
}