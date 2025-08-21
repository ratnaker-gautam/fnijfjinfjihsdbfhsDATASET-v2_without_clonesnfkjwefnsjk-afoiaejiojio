//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char image[1024] = "stego.jpg";
    FILE *fp = fopen(image, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    fread(buffer, 1, 1024, fp);

    // Replace all occurrences of the word "secret" with a specially crafted sequence of bytes
    int i = 0;
    while (buffer[i] != '\0')
    {
        if (strcmp(buffer + i, "secret") == 0)
        {
            buffer[i] = 0x1F;
            buffer[i+1] = 0x8E;
            buffer[i+2] = 0x5A;
            buffer[i+3] = 0xCD;
            i += 5;
        }
        else
        {
            i++;
        }
    }

    fclose(fp);

    fp = fopen(image, "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fwrite(buffer, 1, 1024, fp);

    fclose(fp);

    return EXIT_SUCCESS;
}