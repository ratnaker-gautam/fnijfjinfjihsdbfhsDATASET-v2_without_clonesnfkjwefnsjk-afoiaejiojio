//Code Llama-13B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int num_points;
} Cluster;

typedef struct {
    Cluster clusters[MAX_CLUSTERS];
    int num_clusters;
} Data;

void print_point(Point point) {
    printf("(%.2f, %.2f)\n", point.x, point.y);
}

void print_cluster(Cluster cluster) {
    printf("Cluster: ");
    for (int i = 0; i < cluster.num_points; i++) {
        print_point(cluster.points[i]);
    }
    printf("\n");
}

void print_data(Data data) {
    for (int i = 0; i < data.num_clusters; i++) {
        print_cluster(data.clusters[i]);
    }
}

void add_point(Data *data, Point point) {
    if (data->num_clusters == 0) {
        data->clusters[0].points[0] = point;
        data->clusters[0].num_points = 1;
        data->num_clusters = 1;
    } else {
        for (int i = 0; i < data->num_clusters; i++) {
            Cluster *cluster = &data->clusters[i];
            double distance = sqrt(pow(cluster->points[0].x - point.x, 2) + pow(cluster->points[0].y - point.y, 2));
            if (distance <= 1) {
                cluster->points[cluster->num_points] = point;
                cluster->num_points++;
                break;
            }
        }
        if (data->num_clusters < MAX_CLUSTERS) {
            data->clusters[data->num_clusters].points[0] = point;
            data->clusters[data->num_clusters].num_points = 1;
            data->num_clusters++;
        }
    }
}

void cluster(Data *data) {
    for (int i = 0; i < data->num_clusters; i++) {
        Cluster *cluster = &data->clusters[i];
        for (int j = 0; j < cluster->num_points; j++) {
            for (int k = j + 1; k < cluster->num_points; k++) {
                double distance = sqrt(pow(cluster->points[j].x - cluster->points[k].x, 2) + pow(cluster->points[j].y - cluster->points[k].y, 2));
                if (distance <= 1) {
                    cluster->points[cluster->num_points] = cluster->points[k];
                    cluster->num_points++;
                }
            }
        }
    }
}

int main() {
    Data data;
    data.num_clusters = 0;
    Point points[MAX_POINTS];
    points[0] = (Point){0, 0};
    points[1] = (Point){1, 0};
    points[2] = (Point){1, 1};
    points[3] = (Point){0, 1};
    points[4] = (Point){0.5, 0.5};
    points[5] = (Point){1.5, 0.5};
    points[6] = (Point){1.5, 1.5};
    points[7] = (Point){0.5, 1.5};
    for (int i = 0; i < 8; i++) {
        add_point(&data, points[i]);
    }
    cluster(&data);
    print_data(data);
    return 0;
}