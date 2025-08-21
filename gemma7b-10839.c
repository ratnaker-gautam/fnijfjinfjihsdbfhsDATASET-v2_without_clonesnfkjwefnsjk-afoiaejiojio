//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    char image[MAX_SIZE];
    char message[MAX_SIZE];

    // Read the image file
    FILE *fp = fopen("image.jpg", "rb");
    fread(image, MAX_SIZE, 1, fp);
    fclose(fp);

    // Get the message from the user
    printf("Enter your secret message: ");
    scanf("%s", message);

    // Hide the message in the image
    hide_message(image, message);

    // Save the modified image
    fp = fopen("secret_image.jpg", "wb");
    fwrite(image, MAX_SIZE, 1, fp);
    fclose(fp);

    // Print a confirmation message
    printf("Secret message hidden successfully!");

    return 0;
}

void hide_message(char *image, char *message)
{
    // Calculate the size of the message
    int message_length = strlen(message);

    // Iterate over the image pixels
    for (int i = 0; i < MAX_SIZE; i++)
    {
        // If the pixel value is even, set the LSB of the pixel to the message bit
        if (image[i] % 2 == 0)
        {
            image[i] ^= message[message_length - 1];
            message_length--;
        }
    }
}