//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define DIM 2

int main()
{
    // Data Points
    int points[MAX_POINTS][DIM] = {{
        {1, 1},
        {3, 2},
        {2, 4},
        {4, 3},
        {2, 3},
        {3, 4},
        {2, 2},
        {4, 2}
    }};

    // Distance Matrix
    double distance_matrix[MAX_POINTS][MAX_POINTS] = {0};

    // Calculate Distances
    for (int i = 0; i < MAX_POINTS; i++)
    {
        for (int j = 0; j < MAX_POINTS; j++)
        {
            distance_matrix[i][j] = sqrt(pow(points[i][0] - points[j][0], 2) + pow(points[i][1] - points[j][1], 2));
        }
    }

    // Hierarchical Clustering
    int clusters[MAX_POINTS] = {0};
    int k = 0;
    double min_distance = 1000000;

    while (k < MAX_POINTS)
    {
        for (int i = 0; i < MAX_POINTS; i++)
        {
            for (int j = 0; j < MAX_POINTS; j++)
            {
                if (distance_matrix[i][j] < min_distance)
                {
                    min_distance = distance_matrix[i][j];
                    clusters[i] = clusters[j];
                }
            }
        }

        k++;
        min_distance = 1000000;
    }

    // Print Clusters
    for (int i = 0; i < MAX_POINTS; i++)
    {
        printf("Point %d belongs to Cluster %d\n", points[i][0], clusters[i]);
    }

    return 0;
}