//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: portable
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Secret message to be hidden
    char secret_msg[] = "This is a secret message.";

    // Image file to hide the message in
    FILE* img_file = fopen("image.jpg", "rb");

    // Check if the file is open
    if (img_file == NULL)
    {
        printf("Error opening file.\n");
        exit(1);
    }

    // Get the image file size
    int img_size = fileSize(img_file);

    // Allocate memory for the hidden message
    char* hidden_msg = malloc(img_size);

    // Hide the message in the image
    hide_message(img_file, secret_msg, hidden_msg, img_size);

    // Free the memory
    free(hidden_msg);

    // Close the image file
    fclose(img_file);

    // Print the hidden message
    printf("Hidden message: %s\n", hidden_msg);

    return 0;
}

int fileSize(FILE* file)
{
    int size = 0;
    while (!feof(file))
    {
        size++;
        fseek(file, size, SEEK_CUR);
    }
    return size;
}

void hide_message(FILE* file, char* msg, char* hidden_msg, int size)
{
    int i = 0;
    for (i = 0; i < size; i++)
    {
        hidden_msg[i] = (msg[i] & 0x1F) | (rand() % 32) & 0x1F;
    }
    fwrite(hidden_msg, size, 1, file);
}