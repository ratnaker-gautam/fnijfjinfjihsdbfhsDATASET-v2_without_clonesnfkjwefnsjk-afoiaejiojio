//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

int main()
{
    char image[MAX] = "image.jpg";
    FILE *fp;
    int i = 0, j = 0, k = 0, flag = 0;
    char message[MAX] = "This is a secret message";

    fp = fopen(image, "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    while (!feof(fp))
    {
        unsigned char pixel = fgetc(fp);
        image[i++] = pixel;

        if (i % 3 == 0)
        {
            image[i++] = message[j];
            j++;

            if (j == strlen(message))
            {
                flag = 1;
                break;
            }
        }
    }

    if (flag)
    {
        printf("Message embedded successfully.\n");
    }
    else
    {
        printf("Error embedding message.\n");
    }

    fclose(fp);

    return 0;
}