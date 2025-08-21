//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1024

void encrypt(char *msg, int n)
{
    char key[n];
    int i, j, k, l;
    srand(time(NULL));
    for (i = 0; i < n; i++)
    {
        key[i] = (rand() % MAX) + 1;
    }

    for (i = 0; i < strlen(msg); i++)
    {
        k = (msg[i] - 'a' + key[i]) % MAX;
        msg[i] = k + 'a';
    }

    return;
}

void decrypt(char *msg, int n)
{
    char key[n];
    int i, j, k, l;
    srand(time(NULL));
    for (i = 0; i < n; i++)
    {
        key[i] = (rand() % MAX) + 1;
    }

    for (i = 0; i < strlen(msg); i++)
    {
        k = (msg[i] - 'a' - key[i]) % MAX;
        msg[i] = k + 'a';
    }

    return;
}

int main()
{
    char msg[] = "Hello, world!";
    encrypt(msg, strlen(msg));
    printf("%s\n", msg);

    decrypt(msg, strlen(msg));
    printf("%s\n", msg);

    return 0;
}