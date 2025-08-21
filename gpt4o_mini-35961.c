//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    float x;
    float y;
} Position;

typedef struct {
    char name[50];
    Position position;
    float speed;
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    snprintf(v->name, sizeof(v->name), "%s", name);
    v->position.x = 0.0f;
    v->position.y = 0.0f;
    v->speed = 1.0f; // Default speed
}

void moveVehicle(Vehicle *v, float deltaX, float deltaY) {
    v->position.x += deltaX * v->speed;
    v->position.y += deltaY * v->speed;
}

void displayVehiclePosition(Vehicle *v) {
    printf("%s is romantically gliding through the stars at position (%.2f, %.2f)\n", 
           v->name, v->position.x, v->position.y);
}

void celebrateLove(Vehicle *v1, Vehicle *v2) {
    printf("\nA moment of love shared between %s and %s...\n", v1->name, v2->name);
    printf("As the two vehicles dance together in the open air, their paths intertwine.\n");

    float distanceX = v2->position.x - v1->position.x;
    float distanceY = v2->position.y - v1->position.y;
    float distance = sqrt(distanceX * distanceX + distanceY * distanceY);

    if (distance < 5.0f) {
        printf("Their hearts draw nearer, flying as if guided by the same magical force.\n");
    } else {
        printf("Yet, unaware of the other's presence, they traverse their own destinies.\n");
    }
}

void romanticStroll(Vehicle *v) {
    for (int i = 0; i < 10; i++) {
        moveVehicle(v, 0.5f, 0.3f);
        displayVehiclePosition(v);
        sleep(1);
    }

    printf("\nA soft breeze whispers through the air as %s ponders love's mysteries.\n", v->name);
}


int main() {
    // Creating two romantic vehicles
    Vehicle vehicle1, vehicle2;

    initializeVehicle(&vehicle1, "Lover's Heart");
    initializeVehicle(&vehicle2, "Dreamer's Whisper");

    // Vehicle 1 takes a romantic stroll
    romanticStroll(&vehicle1);

    // Vehicle 2 joins in the delightful rendezvous
    romanticStroll(&vehicle2);

    // Celebrating their love for the adventure of life
    celebrateLove(&vehicle1, &vehicle2);

    // A final display of their romantic positions
    displayVehiclePosition(&vehicle1);
    displayVehiclePosition(&vehicle2);

    printf("\nAs the sun sets, Lover's Heart and Dreamer's Whisper drift into the horizon...\n");
    printf("They promise to rendezvous again tomorrow, under a blanket of stars.\n");

    return 0;
}