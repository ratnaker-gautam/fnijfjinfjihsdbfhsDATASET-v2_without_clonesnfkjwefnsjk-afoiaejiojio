//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_DATA_POINTS];
    int num_points;
} Cluster;

void initialize_points(Point *data, int n);
void initialize_clusters(Cluster *clusters, int k);
double euclidean_distance(Point a, Point b);
void assign_points_to_clusters(Point *data, int n, Cluster *clusters, int k);
void update_centroids(Cluster *clusters, int k);
int check_convergence(Cluster *clusters, int k, double threshold);
void k_means(Point *data, int n, int k, double threshold);
void print_clusters(Cluster *clusters, int k);

int main() {
    int n, k;
    double threshold = 0.01;
    Point data[MAX_DATA_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    printf("Enter number of data points (max %d): ", MAX_DATA_POINTS);
    scanf("%d", &n);
    
    if (n > MAX_DATA_POINTS || n <= 0) {
        printf("Invalid number of data points.\n");
        return 1;
    }

    initialize_points(data, n);
    
    printf("Enter number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &k);
    
    if (k > MAX_CLUSTERS || k <= 0) {
        printf("Invalid number of clusters.\n");
        return 1;
    }

    // Perform K-means clustering
    k_means(data, n, k, threshold);

    return 0;
}

void initialize_points(Point *data, int n) {
    // Simple initialization for demonstration purposes
    for (int i = 0; i < n; i++) {
        data[i].x = rand() % 100;
        data[i].y = rand() % 100;
        printf("Data Point %d: (%.2f, %.2f)\n", i + 1, data[i].x, data[i].y);
    }
}

void initialize_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].centroid.x = rand() % 100;
        clusters[i].centroid.y = rand() % 100;
        clusters[i].num_points = 0;
    }
}

double euclidean_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void assign_points_to_clusters(Point *data, int n, Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        clusters[i].num_points = 0; // Reset point count for each cluster
    }

    for (int i = 0; i < n; i++) {
        double min_distance = euclidean_distance(data[i], clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < k; j++) {
            double distance = euclidean_distance(data[i], clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }

        clusters[cluster_index].points[clusters[cluster_index].num_points++] = data[i]; // Add point to cluster
    }
}

void update_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        double sum_x = 0, sum_y = 0;

        for (int j = 0; j < clusters[i].num_points; j++) {
            sum_x += clusters[i].points[j].x;
            sum_y += clusters[i].points[j].y;
        }

        if (clusters[i].num_points > 0) {
            clusters[i].centroid.x = sum_x / clusters[i].num_points;
            clusters[i].centroid.y = sum_y / clusters[i].num_points;
        }
    }
}

int check_convergence(Cluster *clusters, int k, double threshold) {
    for (int i = 0; i < k; i++) {
        double distance = euclidean_distance(clusters[i].centroid, clusters[i].points[0]);
        for (int j = 1; j < clusters[i].num_points; j++) {
            double temp_distance = euclidean_distance(clusters[i].centroid, clusters[i].points[j]);
            distance = fmax(distance, temp_distance);
        }
        if (distance > threshold) {
            return 0; // Not yet converged
        }
    }
    return 1; // Converged
}

void k_means(Point *data, int n, int k, double threshold) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);
    
    for (int iteration = 0; iteration < 100; iteration++) {
        assign_points_to_clusters(data, n, clusters, k);
        update_centroids(clusters, k);

        if (check_convergence(clusters, k, threshold)) {
            printf("Converged after %d iterations.\n", iteration + 1);
            break;
        }
    }
    
    print_clusters(clusters, k);
}

void print_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f) Points:\n", i + 1, clusters[i].centroid.x, clusters[i].centroid.y);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("  Point (%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}