//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define N 1000
#define D 3

typedef struct {
    double x, y, z;
    int cluster;
} Point;

typedef struct {
    double r, g, b;
    int size;
} Gem;

Gem gems[7] = {
    {0.23, 0.43, 0.53, 0},
    {0.35, 0.65, 0.75, 0},
    {0.45, 0.75, 0.85, 0},
    {0.55, 0.85, 0.95, 0},
    {0.65, 0.95, 1.0, 0},
    {0.75, 1.0, 1.0, 0},
    {1.0, 1.0, 1.0, 0}
};

void print_gem_name(Gem gem) {
    switch (gem.size) {
        case 0: printf("Amethyst"); break;
        case 1: printf("Aquamarine"); break;
        case 2: printf("Citrine"); break;
        case 3: printf("Emerald"); break;
        case 4: printf("Ruby"); break;
        case 5: printf("Sapphire"); break;
        case 6: printf("Diamond"); break;
    }
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

int nearest_neighbor(Point query, Point data[]) {
    double min_dist = INFINITY;
    int index = 0;

    for (int i = 0; i < N; i++) {
        double dist = distance(query, data[i]);
        if (dist < min_dist) {
            min_dist = dist;
            index = i;
        }
    }

    return index;
}

int rainbow_clustering(Point data[]) {
    for (int i = 0; i < N; i++) {
        int index = nearest_neighbor(data[i], data);
        data[i].cluster = index;

        Gem gem = gems[index / 10 % 7];
        printf("Point (%lf, %lf, %lf) belongs to %s cluster.\n", data[i].x, data[i].y, data[i].z, gem.r > 0.5 ? "Red" : gem.g > 0.5 ? "Green" : "Blue");

        gem.size++;
    }

    return 0;
}

int main() {
    Point data[N];

    for (int i = 0; i < N; i++) {
        data[i].x = (double) rand() / RAND_MAX * 10;
        data[i].y = (double) rand() / RAND_MAX * 10;
        data[i].z = (double) rand() / RAND_MAX * 10;
    }

    rainbow_clustering(data);

    return 0;
}