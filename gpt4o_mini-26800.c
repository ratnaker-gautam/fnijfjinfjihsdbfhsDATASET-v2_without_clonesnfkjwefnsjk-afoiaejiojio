//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    int count;
    Point points[MAX_POINTS];
} Cluster;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_centroids(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid = points[rand() % num_points];
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(Cluster clusters[], int k, Point points[], int num_points) {
    for (int i = 0; i < num_points; i++) {
        int closest = 0;
        double min_distance = distance(points[i], clusters[0].centroid);
        
        for (int j = 1; j < k; j++) {
            double dist = distance(points[i], clusters[j].centroid);
            if (dist < min_distance) {
                min_distance = dist;
                closest = j;
            }
        }
        
        clusters[closest].points[clusters[closest].count++] = points[i];
    }
}

void update_centroids(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0.0, sum_y = 0.0;
        for (int j = 0; j < clusters[i].count; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }
        if (clusters[i].count > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].count;
            clusters[i].centroid.y = sum_y / clusters[i].count;
        }
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];
    int num_points, k;

    printf("Enter number of points (max %d): ", MAX_POINTS);
    scanf("%d", &num_points);
    
    if (num_points > MAX_POINTS) {
        printf("Too many points!\n");
        return 1;
    }

    printf("Enter the points (x y):\n");
    for (int i = 0; i < num_points; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);

    if (k > MAX_CLUSTERS) {
        printf("Too many clusters!\n");
        return 1;
    }

    srand(time(NULL));
    initialize_centroids(clusters, k, points, num_points);

    for (int iteration = 0; iteration < 100; iteration++) {
        for (int i = 0; i < k; i++)
            clusters[i].count = 0; // Reset counts for this iteration

        assign_points_to_clusters(clusters, k, points, num_points);
        update_centroids(clusters, k);
    }

    // Output results
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i + 1);
        printf(" Centroid: (%.2f, %.2f)\n", clusters[i].centroid.x, clusters[i].centroid.y);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].count; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }

    return 0;
}