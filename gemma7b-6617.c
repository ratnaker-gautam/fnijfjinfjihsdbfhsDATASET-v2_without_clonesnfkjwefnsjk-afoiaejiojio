//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char img[1024] = "a.jpg";
    char msg[1024] = "Hello, world!";

    // Embed message in image using LSB steganography
    steganography(img, msg);

    // Extract message from image
    char extracted_msg[1024] = "";
    steganography_extract(img, extracted_msg);

    // Print extracted message
    printf("%s\n", extracted_msg);

    return 0;
}

void steganography(char *img, char *msg)
{
    // Open image file
    FILE *fp = fopen(img, "r");

    // Get image size
    int img_size = fileSize(img);

    // Allocate memory for hidden message
    char *hidden_msg = malloc(img_size);

    // Embed message in image
    int i = 0;
    for (i = 0; i < strlen(msg); i++)
    {
        hidden_msg[i] = msg[i] & 0x0f;
    }

    // Close image file
    fclose(fp);

    // Save image file
    fp = fopen(img, "w");
    fwrite(hidden_msg, img_size, 1, fp);
    fclose(fp);
}

void steganography_extract(char *img, char *extracted_msg)
{
    // Open image file
    FILE *fp = fopen(img, "r");

    // Get image size
    int img_size = fileSize(img);

    // Allocate memory for hidden message
    char *hidden_msg = malloc(img_size);

    // Extract message from image
    int i = 0;
    for (i = 0; i < img_size; i++)
    {
        hidden_msg[i] = (read(fp, NULL, 1) & 0x0f) >> 2;
    }

    // Close image file
    fclose(fp);

    // Copy extracted message
    strcpy(extracted_msg, hidden_msg);

    // Free memory
    free(hidden_msg);
}

int fileSize(char *img)
{
    FILE *fp = fopen(img, "r");
    fseek(fp, 0L, SEEK_END);
    int size = ftell(fp);
    fclose(fp);
    return size;
}