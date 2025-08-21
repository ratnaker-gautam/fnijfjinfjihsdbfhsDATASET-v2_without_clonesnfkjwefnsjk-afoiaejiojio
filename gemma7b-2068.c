//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char cover_image[MAX_BUFFER_SIZE];
    char message[MAX_BUFFER_SIZE];
    int image_size, message_size;

    // Open the cover image file
    FILE* image_file = fopen("cover.jpg", "rb");
    if (image_file == NULL)
    {
        perror("Error opening image file");
        exit(1);
    }

    // Read the image file into memory
    image_size = fread(cover_image, 1, MAX_BUFFER_SIZE, image_file);
    fclose(image_file);

    // Get the message from the user
    printf("Enter your secret message: ");
    scanf("%s", message);

    // Calculate the message size
    message_size = strlen(message) + 1;

    // Hide the message in the cover image
    hide_message(cover_image, image_size, message, message_size);

    // Save the modified image to a file
    FILE* modified_image_file = fopen("secret.jpg", "wb");
    if (modified_image_file == NULL)
    {
        perror("Error saving modified image");
        exit(1);
    }
    fwrite(cover_image, image_size, 1, modified_image_file);
    fclose(modified_image_file);

    // Print a success message
    printf("Your secret message has been hidden successfully!\n");

    return 0;
}

void hide_message(char* cover_image, int image_size, char* message, int message_size)
{
    int i, j, k;
    for (i = 0; i < image_size; i++)
    {
        for (j = 0; j < message_size; j++)
        {
            for (k = 0; k < 8; k++)
            {
                if ((cover_image[i] & (1 << k)) == 0)
                {
                    cover_image[i] |= (message[j] & (1 << k)) << k;
                }
            }
        }
    }
}