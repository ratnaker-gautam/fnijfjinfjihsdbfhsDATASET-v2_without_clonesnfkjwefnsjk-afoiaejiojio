//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 4096

void steganography_encode(char *cover_image, char *secret_message)
{
    int image_size = 0;
    FILE *fp = fopen(cover_image, "rb");
    if (fp)
    {
        fseek(fp, 0, SEEK_END);
        image_size = ftell(fp);
        fclose(fp);
    }

    int secret_message_length = strlen(secret_message);
    if (secret_message_length > image_size)
    {
        return;
    }

    FILE *fp_cover = fopen(cover_image, "rb");
    FILE *fp_secret = fopen(secret_message, "r");

    char cover_buffer[MAX_BUFFER_SIZE];
    char secret_buffer[MAX_BUFFER_SIZE];

    fread(cover_buffer, image_size, 1, fp_cover);
    fread(secret_buffer, secret_message_length, 1, fp_secret);

    int i = 0;
    for (i = 0; i < secret_message_length; i++)
    {
        cover_buffer[i] ^= secret_buffer[i];
    }

    fclose(fp_cover);
    fclose(fp_secret);

    FILE *fp_out = fopen("stego.jpg", "wb");
    fwrite(cover_buffer, image_size, 1, fp_out);
    fclose(fp_out);
}

int main()
{
    char *cover_image = "image.jpg";
    char *secret_message = "Hello, world!";

    steganography_encode(cover_image, secret_message);

    return 0;
}