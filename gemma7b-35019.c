//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SECRET_KEY "MySecretKey"

void watermark(char *image, char *secret_key)
{
    // Calculate hash of the secret key
    unsigned int hash = 0;
    for (int i = 0; secret_key[i] != '\0'; i++)
    {
        hash = (hash * 33) + secret_key[i];
    }

    // Calculate embedding factor
    int factor = (int)floor(hash / 256.0) + 1;

    // Watermark the image
    FILE *fp = fopen(image, "rb");
    if (fp == NULL)
    {
        return;
    }

    unsigned char data[1024];
    int read_size = fread(data, 1, 1024, fp);
    fclose(fp);

    for (int i = 0; i < read_size; i++)
    {
        // Embed the hash into the image data
        data[i] = (data[i] + factor) % 256;
    }

    fp = fopen(image, "wb");
    if (fp == NULL)
    {
        return;
    }

    fwrite(data, 1, read_size, fp);
    fclose(fp);
}

int main()
{
    char image[] = "image.jpg";
    char secret_key[] = SECRET_KEY;

    watermark(image, secret_key);

    return 0;
}