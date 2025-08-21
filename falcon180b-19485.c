//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 512

int main()
{
    int i, j;
    float data[SIZE][SIZE];
    float watermark[SIZE][SIZE];

    // Generate random watermark
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            watermark[i][j] = rand() % 256;
        }
    }

    // Generate random data
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            data[i][j] = rand() % 256;
        }
    }

    // Embed watermark
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            data[i][j] += watermark[i][j];
        }
    }

    // Save data to file
    FILE *fp;
    fp = fopen("data.bin", "wb");
    if (fp == NULL)
    {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            fwrite(&data[i][j], sizeof(float), 1, fp);
        }
    }

    fclose(fp);

    printf("Watermark successfully embedded!\n");

    return 0;
}