//Gemma-7B DATASET v1.0 Category: Data mining ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

void main()
{
    int i, j, k, l, n, m;
    float x, y, z, w, avg_x, avg_y, avg_z, std_x, std_y, std_z;
    float **data = (float**)malloc(MAX * sizeof(float *));

    // Reading the number of data points
    printf("Enter the number of data points: ");
    scanf("%d", &n);

    // Allocating memory for the data
    data = (float**)realloc(data, n * sizeof(float *));

    // Collecting the data
    for (i = 0; i < n; i++)
    {
        printf("Enter the values of x, y, and z for data point %d: ", i + 1);
        scanf("%f %f %f", &x, &y, &z);

        // Storing the data
        data[i] = (float *)malloc(MAX * sizeof(float));
        data[i][0] = x;
        data[i][1] = y;
        data[i][2] = z;
    }

    // Calculating the average and standard deviation of x, y, and z
    avg_x = 0.0f;
    avg_y = 0.0f;
    avg_z = 0.0f;
    std_x = 0.0f;
    std_y = 0.0f;
    std_z = 0.0f;
    for (i = 0; i < n; i++)
    {
        avg_x += data[i][0];
        avg_y += data[i][1];
        avg_z += data[i][2];
    }
    avg_x /= n;
    avg_y /= n;
    avg_z /= n;
    for (i = 0; i < n; i++)
    {
        std_x += (data[i][0] - avg_x) * (data[i][0] - avg_x);
        std_y += (data[i][1] - avg_y) * (data[i][1] - avg_y);
        std_z += (data[i][2] - avg_z) * (data[i][2] - avg_z);
    }
    std_x = sqrtf(std_x / n);
    std_y = sqrtf(std_y / n);
    std_z = sqrtf(std_z / n);

    // Displaying the results
    printf("The average values are:\n");
    printf("x: %.2f\ny: %.2f\nz: %.2f\n", avg_x, avg_y, avg_z);

    printf("The standard deviation values are:\n");
    printf("x: %.2f\ny: %.2f\nz: %.2f\n", std_x, std_y, std_z);

    // Freeing the memory
    for (i = 0; i < n; i++)
    {
        free(data[i]);
    }
    free(data);

    return 0;
}