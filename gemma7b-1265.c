//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int read_size, write_size;
    char key[] = "SECRET KEY";
    FILE *fp;

    fp = fopen("myfile.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    read_size = read(fp, buffer, MAX_BUFFER_SIZE);
    fclose(fp);

    buffer[read_size] = '\0';

    write_size = encrypt(buffer, key);

    fp = fopen("myfile.enc", "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    fwrite(buffer, write_size, 1, fp);
    fclose(fp);

    return 0;
}

int encrypt(char *buffer, char *key)
{
    int i, key_length = strlen(key);
    char temp[MAX_BUFFER_SIZE];

    for (i = 0; i < key_length; i++)
    {
        buffer[i] ^= key[i];
    }

    return strlen(buffer) + 1;
}