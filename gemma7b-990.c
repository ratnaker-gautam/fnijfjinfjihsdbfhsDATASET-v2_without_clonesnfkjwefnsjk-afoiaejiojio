//Gemma-7B DATASET v1.0 Category: Image Classification system ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Create a 10x10 image matrix
    int img[10][10] = {{1, 1, 1, 1, 1, 1, 0, 0, 0, 0},
                              {1, 1, 1, 1, 1, 1, 1, 0, 0, 0},
                              {1, 1, 1, 1, 1, 0, 0, 0, 0, 0},
                              {1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
                              {1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
                              {1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Calculate the image entropy
    int entropy = calculate_entropy(img);

    // Print the entropy
    printf("Image entropy: %d\n", entropy);

    return 0;
}

int calculate_entropy(int **img)
{
    int rows = 10;
    int cols = 10;
    int pixels = rows * cols;
    int freq[2] = {0, 0};

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (img[r][c] == 1)
            {
                freq[0]++;
            }
            else
            {
                freq[1]++;
            }
        }
    }

    double entropy = -1 * (freq[0] / pixels) * log2(freq[0] / pixels) -
                        (freq[1] / pixels) * log2(freq[1] / pixels);

    return (int) entropy;
}