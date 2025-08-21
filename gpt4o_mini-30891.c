//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_STAR_KNIGHTS 8
#define ORBIT_RADIUS 10

typedef struct Squire {
    char name[30];
    float angle; // Angle representing position in orbit
    float speed; // Speed of orbit
} Squire;

void initializeKnights(Squire knights[]) {
    const char *names[] = {
        "Sir Mercury",
        "Dame Venus",
        "Lord Earth",
        "Lady Mars",
        "Sir Jupiter",
        "Dame Saturn",
        "Lord Uranus",
        "Lady Neptune"
    };

    for(int i = 0; i < NUM_STAR_KNIGHTS; i++) {
        snprintf(knights[i].name, sizeof(knights[i].name), "%s", names[i]);
        knights[i].angle = 0.0f;
        knights[i].speed = (i + 1) * 0.5f; // Speed increases with distance
    }
}

void displayPositions(Squire knights[]) {
    printf("Positional Revelry of the Star Knights:\n");
    for (int i = 0; i < NUM_STAR_KNIGHTS; i++) {
        float x = ORBIT_RADIUS * (i + 1) * cos(knights[i].angle);
        float y = ORBIT_RADIUS * (i + 1) * sin(knights[i].angle);
        printf("%s: (%.2f, %.2f)\n", knights[i].name, x, y);
    }
    printf("\n");
}

void updateKnights(Squire knights[]) {
    for (int i = 0; i < NUM_STAR_KNIGHTS; i++) {
        knights[i].angle += knights[i].speed * 0.1f; // Increment angle based on speed
        if (knights[i].angle > 2 * M_PI) {
            knights[i].angle -= 2 * M_PI; // Wrap angle
        }
    }
}

int main() {
    Squire starKnights[NUM_STAR_KNIGHTS];
    initializeKnights(starKnights);
  
    while (1) {
        displayPositions(starKnights);
        updateKnights(starKnights);
        usleep(300000); // Allow some time for viewing the position
    }

    return 0;
}