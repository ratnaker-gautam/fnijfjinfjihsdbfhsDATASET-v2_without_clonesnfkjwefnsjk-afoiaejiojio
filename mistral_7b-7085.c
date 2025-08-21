//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    double lat, lon;
} point;

void encrypt(char* str, int key) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] = fmod(str[i] + key, 26) + 'a';
        else if (str[i] >= 'A' && str[i] <= 'Z')
            str[i] = fmod(str[i] + key, 26) + 'A';
    }
}

point random_point() {
    point p;
    p.lat = (rand() % 90) + 1.0;
    p.lon = (rand() % 180) + 1.0;
    return p;
}

void print_point(point p) {
    char str[100];
    encrypt(str, 13), sprintf(str, "(%1.2f, %1.2f)", p.lat, p.lon);
    printf("%s\n", str);
}

void simulate_gps(point start, int steps) {
    point current = start;
    int i;
    srand(time(NULL));

    for (i = 1; i <= steps; i++) {
        point next = random_point();
        double distance = sqrt(pow(next.lat - current.lat, 2) + pow(next.lon - current.lon, 2));
        if (distance > 0.01) {
            current = next;
            printf("Move to new location: ");
            print_point(current);
        }
    }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <number_of_steps>\n", argv[0]);
        return 1;
    }

    int steps = atoi(argv[1]);
    point start = { 40.7128, -74.0060 }; // New York City coordinates
    printf("Starting at: ");
    print_point(start);
    simulate_gps(start, steps);

    return 0;
}