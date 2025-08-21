//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char *cover_image = "image.jpg";
    char *secret_message = "This is a secret message.";
    int cover_image_size = 0;
    int secret_message_size = 0;
    int i = 0;
    FILE *fp;

    // Open the cover image file
    fp = fopen(cover_image, "rb");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Get the size of the cover image file
    cover_image_size = file_size(fp);

    // Allocate memory for the secret message
    secret_message_size = strlen(secret_message) + 1;
    char *secret_message_buffer = (char *)malloc(secret_message_size);

    // Read the secret message from the user
    printf("Enter the secret message: ");
    getline(secret_message_buffer, secret_message_size, stdin);

    // Hide the secret message in the cover image
    hide_secret_message(cover_image, secret_message_buffer, cover_image_size);

    // Close the cover image file
    fclose(fp);

    // Print the secret message
    printf("The secret message has been hidden in the cover image.\n");

    return 0;
}

int file_size(FILE *fp)
{
    int file_size = 0;
    int read_bytes = 0;

    while (!feof(fp))
    {
        read_bytes = fread(NULL, 1, 0, fp);
        file_size += read_bytes;
    }

    return file_size;
}

void hide_secret_message(char *cover_image, char *secret_message, int cover_image_size)
{
    int i = 0;
    FILE *fp;

    // Open the cover image file
    fp = fopen(cover_image, "rb");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Hide the secret message in the cover image
    for (i = 0; i < strlen(secret_message); i++)
    {
        fseek(fp, i, SEEK_SET);
        fputc((secret_message[i] & 0x1) << 7 | (secret_message[i] & 0x1), fp);
    }

    // Close the cover image file
    fclose(fp);
}