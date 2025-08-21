//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//Function to flip an image vertically
void flip_vertical(int* image, int height, int width)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            int temp = image[i * width + j];
            image[i * width + j] = image[i * width + width - j - 1];
            image[i * width + width - j - 1] = temp;
        }
    }
}

//Function to flip an image horizontally
void flip_horizontal(int* image, int height, int width)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            int temp = image[i * width + j];
            image[i * width + j] = image[i * width + width - j - 1];
            image[i * width + width - j - 1] = temp;
        }
    }
}

//Function to change brightness/contrast of an image
void change_brightness_contrast(int* image, int height, int width, int brightness, int contrast)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int pixel = image[i * width + j];
            int new_pixel = pixel * (contrast + 1) + (brightness - 128);
            image[i * width + j] = new_pixel;
        }
    }
}

int main()
{
    int height = 3;
    int width = 5;
    int image[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = rand() % 256;
        }
    }

    //Flip image vertically
    flip_vertical(image, height, width);

    //Flip image horizontally
    flip_horizontal(image, height, width);

    //Change brightness and contrast
    change_brightness_contrast(image, height, width, -10, 1.5);

    printf("Original Image:\n");
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped Image (Vertically):\n");
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped Image (Horizontally):\n");
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nBrightness and Contrast Changed Image:\n");
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}