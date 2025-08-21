//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SECRET_MSG_LEN 256

int main()
{
    // Secret message to be hidden
    char secret_msg[] = "This is a secret message";

    // Image file to be used for embedding
    char img_file[] = "image.jpg";

    // Secret message length
    int secret_msg_len = strlen(secret_msg);

    // Make sure the secret message length is within the allowed limit
    if (secret_msg_len > MAX_SECRET_MSG_LEN)
    {
        printf("Error: Secret message length exceeds allowed limit.\n");
        return 1;
    }

    // Open the image file
    FILE *img_file_ptr = fopen(img_file, "rb");

    // Check if the image file is open
    if (img_file_ptr == NULL)
    {
        printf("Error: Unable to open image file.\n");
        return 1;
    }

    // Read the image file into memory
    unsigned char *img_data = (unsigned char *)malloc(100000);
    fread(img_data, 1, 100000, img_file_ptr);

    // Close the image file
    fclose(img_file_ptr);

    // Embed the secret message into the image file
    embed_secret_msg(img_data, secret_msg, secret_msg_len);

    // Save the modified image file
    save_image(img_data, img_file);

    // Print a confirmation message
    printf("Secret message successfully hidden.\n");

    return 0;
}

void embed_secret_msg(unsigned char *img_data, char *secret_msg, int secret_msg_len)
{
    // Calculate the number of pixels in the image
    int num_pixels = (img_data[0] & 0xFF) * (img_data[1] & 0xFF) * (img_data[2] & 0xFF);

    // Embed the secret message bit by bit
    for (int i = 0; i < secret_msg_len; i++)
    {
        // Convert the secret message bit to an integer
        int msg_bit = secret_msg[i] & 0x01;

        // Modify the pixel value based on the secret message bit
        img_data[3] ^= (msg_bit << 2) & 0x0C;
    }
}

void save_image(unsigned char *img_data, char *img_file)
{
    // Open the image file for writing
    FILE *img_file_ptr = fopen(img_file, "wb");

    // Check if the image file is open
    if (img_file_ptr == NULL)
    {
        printf("Error: Unable to save image file.\n");
        return;
    }

    // Write the image data to the file
    fwrite(img_data, 1, 100000, img_file_ptr);

    // Close the image file
    fclose(img_file_ptr);
}