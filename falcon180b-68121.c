//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 8
#define M 8
#define KEY_VALUE 123456789

int main(int argc, char* argv[])
{
    int i, j;
    int img[N][M] = {{0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0},
                    {0, 0, 0, 0, 0, 0, 0, 0}};
    int watermarked_img[N][M];

    // Embedding the watermark
    for(i = 0; i < N; i++)
    {
        for(j = 0; j < M; j++)
        {
            if((i + j) % 2 == 0)
            {
                watermarked_img[i][j] = img[i][j] + KEY_VALUE;
            }
            else
            {
                watermarked_img[i][j] = img[i][j] - KEY_VALUE;
            }
        }
    }

    // Displaying the watermarked image
    printf("Watermarked Image:\n");
    for(i = 0; i < N; i++)
    {
        for(j = 0; j < M; j++)
        {
            printf("%d ", watermarked_img[i][j]);
        }
        printf("\n");
    }

    return 0;
}