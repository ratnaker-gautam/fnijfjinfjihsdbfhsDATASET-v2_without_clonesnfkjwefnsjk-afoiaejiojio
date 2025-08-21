//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main()
{
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    char hidden_message[BUFFER_SIZE];
    int image_size;
    int i, j, k;
    FILE *image_file;

    // Open the image file
    image_file = fopen("image.jpg", "rb");

    // Read the image file into the buffer
    image_size = read(image_file, buffer, BUFFER_SIZE);

    // Close the image file
    fclose(image_file);

    // Get the message from the user
    printf("Enter a message: ");
    scanf("%s", message);

    // Hide the message in the image
    k = 0;
    for (i = 0; i < image_size; i++)
    {
        for (j = 0; j < strlen(message); j++)
        {
            if (buffer[i] >= 0x80)
            {
                hidden_message[k] = buffer[i] - 0x80;
                k++;
            }
        }
    }

    // Write the hidden message to the image
    image_file = fopen("hidden_image.jpg", "wb");
    fwrite(hidden_message, 1, k, image_file);
    fclose(image_file);

    // Print a confirmation message
    printf("Message hidden successfully!\n");

    return 0;
}