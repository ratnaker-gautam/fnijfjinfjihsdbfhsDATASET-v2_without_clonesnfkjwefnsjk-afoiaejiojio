//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define INFINITY 1e9

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} PointCloud;

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.y - b.y) * (a.x - b.x) * (a.y - b.y));
}

void add_point(PointCloud *cloud, double x, double y) {
    if (cloud->count < MAX_POINTS) {
        cloud->points[cloud->count].x = x;
        cloud->points[cloud->count].y = y;
        cloud->count++;
    } else {
        printf("Point cloud is full!\n");
    }
}

void find_closest_pair(PointCloud *cloud, Point *p1, Point *p2) {
    double min_distance = INFINITY;
    for (int i = 0; i < cloud->count; i++) {
        for (int j = i + 1; j < cloud->count; j++) {
            double dist = distance(cloud->points[i], cloud->points[j]);
            if (dist < min_distance) {
                min_distance = dist;
                *p1 = cloud->points[i];
                *p2 = cloud->points[j];
            }
        }
    }
}

void display_points(PointCloud *cloud) {
    for (int i = 0; i < cloud->count; i++) {
        printf("Point %d: (%.2lf, %.2lf)\n", i + 1, cloud->points[i].x, cloud->points[i].y);
    }
}

void create_bunkers(PointCloud *bunkers) {
    // Simulate adding bunker locations in a post-apocalyptic world
    add_point(bunkers, 10.0, 20.0);
    add_point(bunkers, 15.0, 25.0);
    add_point(bunkers, 30.0, 35.0);
    add_point(bunkers, 40.0, 45.0);
    add_point(bunkers, 5.0, 90.0);
    add_point(bunkers, 50.0, 100.0);
}

int main() {
    PointCloud bunkers = { .count = 0 };
    create_bunkers(&bunkers);
    
    printf("Survivor Bunkers Info:\n");
    display_points(&bunkers);
    
    Point closest_p1, closest_p2;
    find_closest_pair(&bunkers, &closest_p1, &closest_p2);
    
    printf("Closest bunkers are at (%.2lf, %.2lf) and (%.2lf, %.2lf)\n",
           closest_p1.x, closest_p1.y, closest_p2.x, closest_p2.y);
    
    printf("Stay vigilant. Decay lurks at every corner. Trust no one.\n");
    return 0;
}