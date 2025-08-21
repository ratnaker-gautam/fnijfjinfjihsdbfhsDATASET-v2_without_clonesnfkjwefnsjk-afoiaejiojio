//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECRET_MSG "Romeo and Juliet"

int main()
{
    char image[1024];
    FILE* fp;

    // Open the image file
    fp = fopen("image.jpg", "rb");

    // Read the image data into the buffer
    fread(image, 1, 1024, fp);

    // Hide the secret message in the image
    hide_secret(image, SECRET_MSG);

    // Save the modified image file
    fclose(fp);
    fp = fopen("image_modified.jpg", "wb");
    fwrite(image, 1, 1024, fp);
    fclose(fp);

    return 0;
}

void hide_secret(char* image, char* secret_msg)
{
    int i = 0;
    int msg_len = strlen(secret_msg);

    // Iterate over the image data
    for (i = 0; i < 1024; i++)
    {
        // If the message length is reached, reset the LSB of the pixel
        if (i % 3 == msg_len - 1)
        {
            image[i] &= 0xFC;
        }

        // Otherwise, XOR the secret message bit with the LSB of the pixel
        else
        {
            image[i] ^= secret_msg[i % msg_len] & 0x01;
        }
    }
}