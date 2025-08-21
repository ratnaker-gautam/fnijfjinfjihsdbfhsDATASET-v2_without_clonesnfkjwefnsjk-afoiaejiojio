//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371

struct point {
    double latitude;
    double longitude;
};

double distance(struct point p1, struct point p2) {
    double dlat = p2.latitude - p1.latitude;
    double dlon = p2.longitude - p1.longitude;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(p1.latitude) * cos(p2.latitude) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void print_point(struct point p) {
    printf("%.6f, %.6f\n", p.latitude, p.longitude);
}

int main() {
    srand(time(NULL));

    int num_points = rand() % 10 + 2;
    struct point points[num_points];

    for (int i = 0; i < num_points; i++) {
        points[i].latitude = rand() % 90 - 45;
        points[i].longitude = rand() % 180 - 90;
    }

    printf("Happy GPS Navigation Simulation!\n");
    printf("You have %d locations to visit:\n", num_points);

    for (int i = 0; i < num_points - 1; i++) {
        int j = i + 1;
        while (j < num_points) {
            double distance_ij = distance(points[i], points[j]);
            double distance_ik = distance(points[i], points[0]);
            double distance_jk = distance(points[j], points[0]);

            if (distance_ij < distance_ik && distance_ij < distance_jk) {
                printf("Go from ");
                print_point(points[i]);
                printf(" to ");
                print_point(points[j]);
                printf("\n");
                break;
            }

            j++;
        }
    }

    return 0;
}