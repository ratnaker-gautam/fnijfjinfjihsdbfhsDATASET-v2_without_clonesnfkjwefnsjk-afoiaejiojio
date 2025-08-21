//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 100
#define BUFFER_SIZE 256

typedef struct {
    double x;
    double y;
    double z;  // Height in surreal space
    char description[BUFFER_SIZE];
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Journey;

void initializeJourney(Journey* journey) {
    journey->count = 0;
}

void addPoint(Journey* journey, double x, double y, double z, const char* description) {
    if (journey->count < MAX_POINTS) {
        journey->points[journey->count].x = x;
        journey->points[journey->count].y = y;
        journey->points[journey->count].z = z;
        strncpy(journey->points[journey->count].description, description, BUFFER_SIZE - 1);
        journey->points[journey->count].description[BUFFER_SIZE - 1] = '\0';
        journey->count++;
    }
}

void surrealPrint(const Journey* journey) {
    printf("\nEmbarking on a surrealist journey:\n");
    for (int i = 0; i < journey->count; i++) {
        printf("Point %d | Coordinates: (%.2f, %.2f, %.2f) - %s\n",
               i + 1,
               journey->points[i].x,
               journey->points[i].y,
               journey->points[i].z,
               journey->points[i].description);
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2) + pow(b.z - a.z, 2));
}

void navigateJourney(const Journey* journey) {
    if (journey->count < 2) {
        printf("At least two points are required to navigate!\n");
        return;
    }
    
    printf("\nNavigating through surreal landscapes:\n");
    double totalDistance = 0.0;

    for (int i = 0; i < journey->count - 1; i++) {
        double distance = calculateDistance(journey->points[i], journey->points[i + 1]);
        totalDistance += distance;

        printf("From point %d to point %d: %.2f units\n",
               i + 1, i + 2, distance);
    }
    printf("Total surreal distance traveled: %.2f units\n", totalDistance);
}

void randomSurrealPoint(Point* point) {
    point->x = (rand() % 200) - 100; // Random x from -100 to 100
    point->y = (rand() % 200) - 100; // Random y from -100 to 100
    point->z = (rand() % 200) - 100; // Random z from -100 to 100
}

void defineSurrealJourney(Journey* journey) {
    const char* descriptions[] = {
        "Floating on dreams",
        "Under a sky of melting clocks",
        "At the edge of the impossible",
        "Whispers of the unspoken",
        "Dancing thoughts in the void"
    };
    srand(time(0));

    for (int i = 0; i < MAX_POINTS; i++) {
        Point point;
        randomSurrealPoint(&point);
        addPoint(journey, point.x, point.y, point.z, descriptions[rand() % (sizeof(descriptions) / sizeof(descriptions[0]))]);
    }
}

int main() {
    Journey journey;
    initializeJourney(&journey);

    defineSurrealJourney(&journey);
    surrealPrint(&journey);
    navigateJourney(&journey);

    return 0;
}