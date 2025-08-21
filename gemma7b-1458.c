//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <math.h>

#define MAX_SITES 10

typedef struct site {
    char name[20];
    double lat;
    double lng;
    double distance;
} site;

site sites[MAX_SITES] = {
    {"New York", 40.7128, -74.0060, 0.0},
    {"Los Angeles", 34.0522, -118.2437, 100.0},
    {"Chicago", 41.8781, -87.6298, 200.0},
    {"Miami", 25.7658, -80.2568, 300.0},
    {"San Francisco", 37.7333, -122.4167, 400.0},
    {"San Jose", 37.3326, -122.0314, 500.0},
    {"Boston", 42.3601, -71.0588, 600.0},
    {"Philadelphia", 39.9833, -75.1181, 700.0},
    {"Dallas", 32.7749, -96.8252, 800.0},
    {"San Diego", 32.7158, -117.1622, 900.0}
};

int main() {
    int i;
    double current_lat, current_lng;
    double target_lat, target_lng;

    printf("Enter your current latitude: ");
    scanf("%lf", &current_lat);

    printf("Enter your current longitude: ");
    scanf("%lf", &current_lng);

    printf("Enter the target latitude: ");
    scanf("%lf", &target_lat);

    printf("Enter the target longitude: ");
    scanf("%lf", &target_lng);

    for (i = 0; i < MAX_SITES; i++) {
        sites[i].distance = sqrt(pow(sites[i].lat - current_lat, 2) + pow(sites[i].lng - current_lng, 2));
    }

    site closest_site = sites[0];
    for (i = 1; i < MAX_SITES; i++) {
        if (sites[i].distance < closest_site.distance) {
            closest_site = sites[i];
        }
    }

    printf("The closest site is: %s", closest_site.name);
    printf("\nDistance to closest site: %.2f miles", closest_site.distance);

    return 0;
}