//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    char image[MAX_SIZE] = "";
    char message[MAX_SIZE] = "";

    // Read the image and message from the user
    printf("Enter the image file path: ");
    scanf("%s", image);

    printf("Enter the message: ");
    scanf("%s", message);

    // Hide the message in the image
    steganography(image, message);

    // Print the steganographed image
    printf("Steganographed image: %s\n", image);

    return 0;
}

void steganography(char *image, char *message)
{
    FILE *fp = fopen(image, "r");
    FILE *fp_out = fopen("steganographed.jpg", "w");

    // Read the image data
    unsigned char image_data[MAX_SIZE];
    fread(image_data, MAX_SIZE, 1, fp);

    // Calculate the message length
    int message_length = strlen(message);

    // Hide the message in the LSB of the image pixels
    for (int i = 0; i < message_length; i++)
    {
        image_data[i] ^= message[i];
    }

    // Write the steganographed image data to a file
    fwrite(image_data, MAX_SIZE, 1, fp_out);

    fclose(fp);
    fclose(fp_out);
}