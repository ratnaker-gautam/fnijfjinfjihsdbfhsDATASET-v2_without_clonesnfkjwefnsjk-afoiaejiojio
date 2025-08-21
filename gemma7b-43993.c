//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

int main()
{
    // Define the data points
    double x[MAX_POINTS], y[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++)
    {
        x[i] = rand() % 100;
        y[i] = rand() % 100;
    }

    // Calculate the distances between each point and every other point
    double distance[MAX_POINTS][MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++)
    {
        for (int j = 0; j < MAX_POINTS; j++)
        {
            distance[i][j] = sqrt(pow(x[i] - x[j], 2) + pow(y[i] - y[j], 2));
        }
    }

    // Create the cluster assignments
    int cluster[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++)
    {
        cluster[i] = -1;
    }

    // Assign points to clusters based on the nearest neighbor
    int k = 0;
    for (int i = 0; i < MAX_POINTS; i++)
    {
        int nearest_neighbor = -1;
        double nearest_distance = MAX_POINTS;
        for (int j = 0; j < MAX_POINTS; j++)
        {
            if (distance[i][j] < nearest_distance)
            {
                nearest_neighbor = j;
                nearest_distance = distance[i][j];
            }
        }
        cluster[i] = nearest_neighbor;
    }

    // Print the cluster assignments
    for (int i = 0; i < MAX_POINTS; i++)
    {
        printf("Point %d is assigned to Cluster %d\n", i, cluster[i]);
    }

    return 0;
}