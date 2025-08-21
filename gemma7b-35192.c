//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECRET_MSG "This message is hidden within the code."

int main()
{
    int i, j, k, flag = 0;
    char img[1024] = "stego.jpg";
    FILE *fp;

    // Open the image file
    fp = fopen(img, "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    // Read the image data
    fread(img, 1, 1024, fp);

    // Search for the hidden message
    for (i = 0; i < 1024; i++)
    {
        for (j = 0; j < strlen(SECRET_MSG); j++)
        {
            if (img[i] == SECRET_MSG[j])
            {
                flag = 1;
                break;
            }
        }
    }

    // If the message is found, print it
    if (flag)
    {
        printf("The hidden message is:\n");
        printf("%s\n", SECRET_MSG);
    }
    else
    {
        printf("No hidden message found.\n");
    }

    // Close the image file
    fclose(fp);

    return 0;
}