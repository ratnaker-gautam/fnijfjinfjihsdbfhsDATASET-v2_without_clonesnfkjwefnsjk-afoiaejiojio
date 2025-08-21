//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

void cluster(int **arr, int n, int k)
{
    int i, j, d, h, centroid[k], cluster_id[n];
    double distance, min_distance, sum_distance = 0.0;

    // Calculate the centroid of each cluster
    for (h = 0; h < k; h++)
    {
        centroid[h] = 0;
        for (i = 0; i < n; i++)
        {
            distance = sqrt(pow(arr[i][0] - centroid[h], 2) + pow(arr[i][1] - centroid[h], 2));
            if (distance < min_distance)
            {
                min_distance = distance;
                cluster_id[i] = h;
            }
        }
        centroid[h] = (sum_distance / n) + centroid[h];
    }

    // Print the cluster memberships
    for (i = 0; i < n; i++)
    {
        printf("Element %d belongs to Cluster %d\n", arr[i][0], cluster_id[i]);
    }
}

int main()
{
    int n, k, **arr;

    // Get the number of elements and clusters
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the number of clusters: ");
    scanf("%d", &k);

    // Allocate memory for the array
    arr = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
    {
        arr[i] = (int *)malloc(2 * sizeof(int));
    }

    // Get the elements
    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &arr[i][0], &arr[i][1]);
    }

    // Cluster the elements
    cluster(arr, n, k);

    return 0;
}