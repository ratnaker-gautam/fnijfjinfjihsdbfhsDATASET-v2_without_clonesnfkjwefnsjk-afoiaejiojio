//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int assigned_points;
} Cluster;

void generate_random_points(Point *points, int num_points) {
    for (int i = 0; i < num_points; i++) {
        points[i].x = (rand() % 100) + (rand() / (double)RAND_MAX);
        points[i].y = (rand() % 100) + (rand() / (double)RAND_MAX);
    }
}

double calculate_distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void initialize_clusters(Cluster *clusters, int num_clusters, Point *points, int num_points) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].center = points[rand() % num_points];
        clusters[i].assigned_points = 0;
    }
}

void assign_points_to_clusters(Point *points, Cluster *clusters, int num_points, int num_clusters) {
    for (int i = 0; i < num_points; i++) {
        int closest_cluster = 0;
        double closest_distance = calculate_distance(points[i], clusters[0].center);
        
        for (int j = 1; j < num_clusters; j++) {
            double distance = calculate_distance(points[i], clusters[j].center);
            if (distance < closest_distance) {
                closest_distance = distance;
                closest_cluster = j;
            }
        }
        
        clusters[closest_cluster].points[clusters[closest_cluster].assigned_points++] = points[i];
    }
}

void update_centers(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        double new_x = 0, new_y = 0;
        for (int j = 0; j < clusters[i].assigned_points; j++) {
            new_x += clusters[i].points[j].x;
            new_y += clusters[i].points[j].y;
        }
        if (clusters[i].assigned_points > 0) {
            clusters[i].center.x = new_x / clusters[i].assigned_points;
            clusters[i].center.y = new_y / clusters[i].assigned_points;
        }
    }
}

void display_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Center(%.2f, %.2f), Points:\n", i, clusters[i].center.x, clusters[i].center.y);
        for (int j = 0; j < clusters[i].assigned_points; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
        printf("Total assigned points: %d\n", clusters[i].assigned_points);
    }
}

void reset_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].assigned_points = 0;
    }
}

int main() {
    srand(time(0));
    
    int num_points = 50;
    int num_clusters = 3;

    Point points[MAX_POINTS];
    generate_random_points(points, num_points);
    
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters, points, num_points);
    
    int max_iterations = 100;
    for (int iter = 0; iter < max_iterations; iter++) {
        reset_clusters(clusters, num_clusters);
        assign_points_to_clusters(points, clusters, num_points, num_clusters);
        update_centers(clusters, num_clusters);
    }

    display_clusters(clusters, num_clusters);
    
    return 0;
}