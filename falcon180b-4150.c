//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

#define PI 3.14159265358979323846

struct point {
    double latitude;
    double longitude;
};

struct point current_location;
struct point destination;
double distance;
double speed;
double time_taken;

void init() {
    srand(time(NULL));
    current_location.latitude = rand() % 90 + 1;
    current_location.longitude = rand() % 180 + 1;
    destination.latitude = rand() % 90 + 1;
    destination.longitude = rand() % 180 + 1;
    speed = 10;
    time_taken = 0;
}

void move() {
    double dlat = destination.latitude - current_location.latitude;
    double dlon = destination.longitude - current_location.longitude;
    distance = sqrt(pow(dlat, 2) + pow(dlon, 2));
    double brng = atan2(dlon, dlat);
    double d = distance / 6371; // Earth's radius in km
    double c = cos(brng);
    double a = sin(brng) * cos(dlat);
    double b = sin(brng) * sin(dlat);
    double x = c * d;
    double y = a * d;
    current_location.latitude += y;
    current_location.longitude += x;
    time_taken += speed / distance;
}

void display() {
    printf("Current location: %.2f, %.2f\n", current_location.latitude, current_location.longitude);
    printf("Destination: %.2f, %.2f\n", destination.latitude, destination.longitude);
    printf("Distance: %.2f km\n", distance);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Speed: %.2f km/s\n", speed);
}

int main() {
    init();
    int choice;
    do {
        system("clear");
        printf("GPS Navigation Simulation\n");
        printf("1. Move\n");
        printf("2. Display\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                move();
                break;
            case 2:
                display();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while(1);
    return 0;
}