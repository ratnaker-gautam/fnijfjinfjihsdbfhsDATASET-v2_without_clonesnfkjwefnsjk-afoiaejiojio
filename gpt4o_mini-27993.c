//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GALAXY_SIZE 10
#define MAX_STARS 5
#define BLACK_HOLE_RADIUS 1.0

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    char name[20];
    Point position;
} Star;

typedef struct {
    Point position;
} BlackHole;

Star stars[MAX_STARS];
BlackHole blackHoles[2]; // For simplicity, we're using 2 black holes
Point shipPosition = {0.0, 0.0};

// Function to initialize stars in the galaxy
void initializeGalaxy() {
    srand(time(NULL));
    for (int i = 0; i < MAX_STARS; i++) {
        snprintf(stars[i].name, sizeof(stars[i].name), "Star_%d", i+1);
        stars[i].position.x = (rand() % GALAXY_SIZE) - (GALAXY_SIZE / 2);
        stars[i].position.y = (rand() % GALAXY_SIZE) - (GALAXY_SIZE / 2);
    }
    
    // Initialize black holes
    for (int i = 0; i < 2; i++) {
        blackHoles[i].position.x = (rand() % GALAXY_SIZE) - (GALAXY_SIZE / 2);
        blackHoles[i].position.y = (rand() % GALAXY_SIZE) - (GALAXY_SIZE / 2);
    }
}

// Function to calculate distance between two points
double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

// Function to move the ship
void moveShip(double deltaX, double deltaY) {
    shipPosition.x += deltaX;
    shipPosition.y += deltaY;
    
    // Check black hole collision
    for (int i = 0; i < 2; i++) {
        if (calculateDistance(shipPosition, blackHoles[i].position) < BLACK_HOLE_RADIUS) {
            printf("You've been pulled into a black hole! Game over.\n");
            exit(0);
        }
    }
}

// Function to print current status
void printStatus() {
    printf("Current Ship Position: (%.2f, %.2f)\n", shipPosition.x, shipPosition.y);
    printf("Nearby Stars:\n");
    for (int i = 0; i < MAX_STARS; i++) {
        printf("  %s at (%.2f, %.2f)\n", stars[i].name, stars[i].position.x, stars[i].position.y);
    }
    
    printf("Black Holes located at:\n");
    for (int i = 0; i < 2; i++) {
        printf("  Black Hole %d at (%.2f, %.2f)\n", i + 1, blackHoles[i].position.x, blackHoles[i].position.y);
    }
}

int main() {
    initializeGalaxy();
    char command[10];
    double deltaX, deltaY;

    while (1) {
        printStatus();
        printf("Enter command (move <x> <y> / exit): ");
        fgets(command, sizeof(command), stdin);

        if (sscanf(command, "move %lf %lf", &deltaX, &deltaY) == 2) {
            moveShip(deltaX, deltaY);
        } else if (strcmp(command, "exit\n") == 0) {
            printf("Exiting the game. Thanks for playing!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
    
    return 0;
}