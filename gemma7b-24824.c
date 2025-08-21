//Gemma-7B DATASET v1.0 Category: Data mining ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main()
{
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    float a, b, c, d, e, f, g, h, i_avg, avg_diff, std_dev;

    // Reading the data from a file
    FILE *fp = fopen("data.txt", "r");
    fscanf(fp, "%d", &n);

    // Allocating memory for the data
    int *arr = (int *)malloc(n * sizeof(int));
    fscanf(fp, "%d", arr);

    // Calculating the average of the data
    i_avg = 0;
    for (i = 0; i < n; i++)
    {
        i_avg += arr[i];
    }
    i_avg /= n;

    // Calculating the average difference
    avg_diff = 0;
    for (i = 0; i < n; i++)
    {
        avg_diff += abs(arr[i] - i_avg);
    }
    avg_diff /= n;

    // Calculating the standard deviation
    std_dev = 0;
    for (i = 0; i < n; i++)
    {
        std_dev += pow(arr[i] - i_avg, 2);
    }
    std_dev = sqrt(std_dev / n);

    // Printing the results
    printf("The average of the data is: %.2f\n", i_avg);
    printf("The average difference is: %.2f\n", avg_diff);
    printf("The standard deviation is: %.2f\n", std_dev);

    fclose(fp);
    free(arr);

    return 0;
}