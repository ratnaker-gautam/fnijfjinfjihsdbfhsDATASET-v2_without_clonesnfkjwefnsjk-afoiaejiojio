//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STEPS 1000

typedef struct {
    int x;
    int y;
    int z;
} Coordinate;

typedef struct {
    Coordinate origin;
    Coordinate destination;
    float distance;
} TravelPlan;

int main() {
    int steps;
    TravelPlan plan;

    printf("Enter the number of steps: ");
    scanf("%d", &steps);

    plan.origin.x = 0;
    plan.origin.y = 0;
    plan.origin.z = 0;
    plan.destination.x = 0;
    plan.destination.y = 0;
    plan.destination.z = 0;
    plan.distance = sqrt(pow(plan.destination.x - plan.origin.x, 2) + pow(plan.destination.y - plan.origin.y, 2) + pow(plan.destination.z - plan.origin.z, 2));

    for (int i = 0; i < steps; i++) {
        Coordinate current;
        current.x = plan.origin.x + (rand() % (plan.destination.x - plan.origin.x) + plan.origin.x) / 2;
        current.y = plan.origin.y + (rand() % (plan.destination.y - plan.origin.y) + plan.origin.y) / 2;
        current.z = plan.origin.z + (rand() % (plan.destination.z - plan.origin.z) + plan.origin.z) / 2;

        printf("Step %d: (%d, %d, %d)\n", i + 1, current.x, current.y, current.z);

        if (fabs(current.x - plan.destination.x) < 0.01 && fabs(current.y - plan.destination.y) < 0.01 && fabs(current.z - plan.destination.z) < 0.01) {
            printf("Destination reached after %d steps!\n", i + 1);
            break;
        }

        if (current.x < -1000 || current.y < -1000 || current.z < -1000 || current.x > 1000 || current.y > 1000 || current.z > 1000) {
            printf("Ouch! You've hit a wall.\n");
            break;
        }
    }

    return 0;
}