//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

#define SIZE 512
#define PIXELS 256

int main()
{
    srand(time(NULL));
    int image[SIZE][SIZE], watermark[SIZE][SIZE];
    int pixel, x, y, k, i, j, count;
    float alpha, beta;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            image[i][j] = rand()%256;
        }
    }

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            watermark[i][j] = rand()%256;
        }
    }

    printf("Enter the location of the watermark:\n");
    scanf("%d %d", &x, &y);

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(i>=x && i<x+PIXELS && j>=y && j<y+PIXELS)
            {
                beta = (float)watermark[i-x][j-y]/256.0;
                beta = pow(beta, 2.0);
                alpha = 1.0 - beta;
                pixel = image[i][j];
                count = 0;
                k = -1;

                while(k < 2)
                {
                    k = rand()%3 - 1;
                }

                if(k == 1)
                {
                    image[i][j] = (int)(alpha*pixel + beta*watermark[i-x][j-y]);
                }
                else
                {
                    image[i][j] = (int)(alpha*pixel + beta*watermark[i-x][j-y]) + rand()%6;
                }
            }
            else
            {
                image[i][j] = pixel;
            }
        }
    }

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}