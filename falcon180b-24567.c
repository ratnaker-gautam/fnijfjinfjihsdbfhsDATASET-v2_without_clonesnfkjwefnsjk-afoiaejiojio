//Falcon-180B DATASET v1.0 Category: Encryption ; Style: detailed
#include<stdio.h>
#include<string.h>

#define KEY_SIZE 8
#define BLOCK_SIZE 8

void generate_key(char* key)
{
    int i;
    for(i=0;i<KEY_SIZE;i++)
    {
        key[i] = rand() % 26 + 'a';
    }
}

void encrypt(char* plaintext, char* key, char* ciphertext)
{
    int i, j;
    for(i=0,j=0; i<strlen(plaintext); i++, j++)
    {
        if(j==KEY_SIZE)
        {
            j = 0;
        }
        ciphertext[i] = plaintext[i] ^ key[j];
    }
    ciphertext[strlen(plaintext)] = '\0';
}

void decrypt(char* ciphertext, char* key, char* plaintext)
{
    int i, j;
    for(i=0,j=0; i<strlen(ciphertext); i++, j++)
    {
        if(j==KEY_SIZE)
        {
            j = 0;
        }
        plaintext[i] = ciphertext[i] ^ key[j];
    }
    plaintext[strlen(ciphertext)] = '\0';
}

int main()
{
    char plaintext[100] = "This is a secret message";
    char key[KEY_SIZE] = "abcdefgh";
    char ciphertext[100];
    char decrypted_text[100];

    generate_key(key);
    encrypt(plaintext, key, ciphertext);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(ciphertext, key, decrypted_text);
    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}