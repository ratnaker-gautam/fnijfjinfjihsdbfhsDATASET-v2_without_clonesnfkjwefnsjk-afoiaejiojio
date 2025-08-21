//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    // Define image data
    int image[512][512] = {{0}};

    // Create a grayscale image
    for (int r = 0; r < 512; r++)
    {
        for (int c = 0; c < 512; c++)
        {
            image[r][c] = (r + c) / 2;
        }
    }

    // Apply Gaussian blur
    for (int r = 0; r < 512; r++)
    {
        for (int c = 0; c < 512; c++)
        {
            int sum = 0;
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (image[r + i][c + j] != 0)
                    {
                        sum += image[r + i][c + j];
                    }
                }
            }
            image[r][c] = sum / 9;
        }
    }

    // Display the image
    for (int r = 0; r < 512; r++)
    {
        for (int c = 0; c < 512; c++)
        {
            printf("%d ", image[r][c]);
        }
        printf("\n");
    }

    return 0;
}