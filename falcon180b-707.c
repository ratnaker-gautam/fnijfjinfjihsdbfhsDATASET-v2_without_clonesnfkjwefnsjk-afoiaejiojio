//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main()
{
    int image[HEIGHT][WIDTH];

    // Initialize image with random values
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            image[i][j] = rand() % 256;
        }
    }

    // Print original image
    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip image horizontally
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH / 2; j++)
        {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }

    // Print flipped image
    printf("\nFlipped Image:\n");
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 30;

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            int new_value = (image[i][j] + brightness) * (contrast + 100) / 150;

            if (new_value > 255)
            {
                new_value = 255;
            }
            else if (new_value < 0)
            {
                new_value = 0;
            }

            image[i][j] = new_value;
        }
    }

    // Print modified image
    printf("\nModified Image:\n");
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}