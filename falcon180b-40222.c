//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 10000

int main()
{
    int i, j, k, n;
    double a[SIZE], b[SIZE], c[SIZE];
    FILE *fp;

    for(i=0; i<SIZE; i++)
    {
        a[i] = rand() % 1000;
        b[i] = rand() % 1000;
    }

    fp = fopen("input.txt", "w");
    for(i=0; i<SIZE; i++)
    {
        fprintf(fp, "%d %d\n", a[i], b[i]);
    }
    fclose(fp);

    fp = fopen("input.txt", "r");
    for(i=0; i<SIZE; i++)
    {
        fscanf(fp, "%d %d", &a[i], &b[i]);
    }
    fclose(fp);

    for(i=0; i<SIZE; i++)
    {
        c[i] = a[i] + b[i];
    }

    for(i=0; i<SIZE; i++)
    {
        c[i] = sqrt(c[i]);
    }

    fp = fopen("output.txt", "w");
    for(i=0; i<SIZE; i++)
    {
        fprintf(fp, "%lf\n", c[i]);
    }
    fclose(fp);

    return 0;
}