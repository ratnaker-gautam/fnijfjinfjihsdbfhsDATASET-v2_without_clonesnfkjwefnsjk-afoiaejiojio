//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_SIZE 16

typedef struct Key
{
    unsigned char key[KEY_SIZE];
} Key;

Key generateKey()
{
    Key key;

    for (int i = 0; i < KEY_SIZE; i++)
    {
        key.key[i] = rand() % 256;
    }

    return key;
}

int encryptFile(Key key, char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return -1;
    }

    char buffer[1024];
    int bytesRead = 0;

    while ((bytesRead = fread(buffer, 1, 1024, fp)) > 0)
    {
        for (int i = 0; i < bytesRead; i++)
        {
            buffer[i] ^= key.key[i % KEY_SIZE];
        }

        fwrite(buffer, 1, bytesRead, fp);
    }

    fclose(fp);

    return 0;
}

int main()
{
    Key key = generateKey();
    encryptFile(key, "my_secret.txt");

    return 0;
}