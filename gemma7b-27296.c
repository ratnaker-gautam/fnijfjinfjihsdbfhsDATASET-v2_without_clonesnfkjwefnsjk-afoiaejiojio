//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

void cluster(int **arr, int n, int k)
{
    int i, j, l, d, min_dist, cluster_no = 0;
    float **distance_matrix = (float**)malloc(n * sizeof(float *));
    for (i = 0; i < n; i++)
    {
        distance_matrix[i] = (float *)malloc(n * sizeof(float));
    }

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            distance_matrix[i][j] = sqrtf(pow(arr[i][0] - arr[j][0], 2) + pow(arr[i][1] - arr[j][1], 2));
        }
    }

    for (l = 0; l < k; l++)
    {
        min_dist = MAX;
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n; j++)
            {
                if (i != j && distance_matrix[i][j] < min_dist)
                {
                    min_dist = distance_matrix[i][j];
                    cluster_no = i;
                }
            }
        }

        printf("Point %d is assigned to cluster %d\n", cluster_no, l + 1);
        distance_matrix[cluster_no][cluster_no] = MAX;
    }

    free(distance_matrix);
}

int main()
{
    int n, k;
    printf("Enter the number of points: ");
    scanf("%d", &n);

    printf("Enter the number of clusters: ");
    scanf("%d", &k);

    int **arr = (int**)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        arr[i] = (int *)malloc(2 * sizeof(int));
    }

    printf("Enter the coordinates of each point (x, y):\n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &arr[i][0], &arr[i][1]);
    }

    cluster(arr, n, k);

    return 0;
}