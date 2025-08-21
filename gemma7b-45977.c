//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char image_buffer[MAX_BUFFER_SIZE];
    FILE *fp;
    char secret_message[MAX_BUFFER_SIZE];
    int secret_message_length;

    // Open the image file
    fp = fopen("image.jpg", "rb");

    // Read the image file into the buffer
    fread(image_buffer, MAX_BUFFER_SIZE, 1, fp);

    // Close the image file
    fclose(fp);

    // Get the length of the secret message
    printf("Enter the length of your secret message: ");
    scanf("%d", &secret_message_length);

    // Get the secret message
    printf("Enter your secret message: ");
    scanf("%s", secret_message);

    // Hide the secret message in the image
    hide_secret_message(image_buffer, secret_message, secret_message_length);

    // Save the modified image file
    fp = fopen("secret_image.jpg", "wb");
    fwrite(image_buffer, MAX_BUFFER_SIZE, 1, fp);
    fclose(fp);

    // Print a confirmation message
    printf("Secret message hidden successfully!\n");

    return 0;
}

void hide_secret_message(char *image_buffer, char *secret_message, int secret_message_length)
{
    // Calculate the number of pixels in the image
    int num_pixels = (image_buffer[0] << 8) | image_buffer[1];

    // Calculate the number of bits per pixel
    int num_bits_per_pixel = image_buffer[2] & 0x0f;

    // Calculate the number of secret message bits
    int num_secret_message_bits = secret_message_length * num_bits_per_pixel;

    // Hide the secret message bits in the image
    for (int i = 0; i < num_secret_message_bits; i++)
    {
        image_buffer[i / num_bits_per_pixel] ^= (secret_message[i / num_bits_per_pixel] & 0x01) << (i % num_bits_per_pixel);
    }
}