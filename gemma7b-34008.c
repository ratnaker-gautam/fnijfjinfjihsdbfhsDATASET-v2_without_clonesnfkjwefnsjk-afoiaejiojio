//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void embed_message(char *image_file, char *message)
{
    FILE *fp = fopen(image_file, "rb");
    if (fp == NULL)
    {
        return;
    }

    int image_size = 0;
    char buffer[MAX_BUFFER_SIZE];

    while (!feof(fp))
    {
        int read_size = fread(buffer, 1, MAX_BUFFER_SIZE, fp);
        image_size += read_size;
    }

    fclose(fp);

    int message_length = strlen(message);

    if (message_length > image_size)
    {
        return;
    }

    fp = fopen(image_file, "r+b");
    if (fp == NULL)
    {
        return;
    }

    int i = 0;
    for (i = 0; i < message_length; i++)
    {
        buffer[i] = (buffer[i] & 0x3F) | (message[i] & 0x3F);
    }

    fwrite(buffer, 1, image_size, fp);
    fclose(fp);
}

int main()
{
    char *image_file = "image.jpg";
    char *message = "Hello, world!";

    embed_message(image_file, message);

    return 0;
}