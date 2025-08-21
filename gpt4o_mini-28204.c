//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2

typedef struct {
    double point[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

double euclidean_distance(Point p1, Point p2) {
    double distance = 0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += (p1.point[i] - p2.point[i]) * (p1.point[i] - p2.point[i]);
    }
    return sqrt(distance);
}

void initialize_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].centroid.point[j] = rand() % 100; // Random initialization
        }
        clusters[i].point_count = 0;
    }
}

void assign_points_to_clusters(Point *points, int num_points, Cluster *clusters, int k) {
    for (int i = 0; i < num_points; i++) {
        double min_dist = INFINITY;
        int cluster_index = 0;
        for (int j = 0; j < k; j++) {
            double dist = euclidean_distance(points[i], clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                cluster_index = j;
            }
        }
        clusters[cluster_index].points[clusters[cluster_index].point_count] = points[i];
        clusters[cluster_index].point_count++;
    }
}

void update_centroids(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].point_count == 0) continue; // No points in cluster
        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0;
            for (int l = 0; l < clusters[i].point_count; l++) {
                sum += clusters[i].points[l].point[j];
            }
            clusters[i].centroid.point[j] = sum / clusters[i].point_count;
        }
        clusters[i].point_count = 0; // Reset point count for next iteration
    }
}

void print_clusters(Cluster *clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: Centroid(", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f", clusters[i].centroid.point[j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
    }
}

void cluster_process(Point *points, int num_points, int k, int proc_id) {
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, k);
    
    for (int iteration = 0; iteration < 10; iteration++) {
        assign_points_to_clusters(points, num_points, clusters, k);
        update_centroids(clusters, k);
    }

    char filename[20];
    sprintf(filename, "cluster_%d.txt", proc_id);
    FILE *fptr = fopen(filename, "w");
    for (int i = 0; i < k; i++) {
        fprintf(fptr, "Cluster %d: Centroid(", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            fprintf(fptr, "%f", clusters[i].centroid.point[j]);
            if (j < DIMENSIONS - 1) fprintf(fptr, ", ");
        }
        fprintf(fptr, ")\n");
    }
    fclose(fptr);
}

int main() {
    int num_points = 20;
    Point points[MAX_POINTS];

    // Randomly generate points
    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            points[i].point[j] = rand() % 100; // Example range: 0-100
        }
    }

    int k = 3; // Number of clusters
    int num_processes = 5;
    pid_t pids[num_processes];

    for (int i = 0; i < num_processes; i++) {
        int p = fork();
        if (p == 0) {
            // Child process
            int start = (i * num_points) / num_processes;
            int end = ((i + 1) * num_points) / num_processes;
            Point local_points[MAX_POINTS];
            memcpy(local_points, points + start, (end - start) * sizeof(Point));
            cluster_process(local_points, end - start, k, i);
            exit(0);
        } else {
            pids[i] = p;
        }
    }
    
    for (int i = 0; i < num_processes; i++) {
        waitpid(pids[i], NULL, 0);
    }

    printf("Clustering complete. Check cluster_x.txt files for cluster centroids.\n");
    return 0;
}