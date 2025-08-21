//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define MAX_CITIES 50
#define MAX_DISTANCE 1000
#define MAP_SIZE 10

typedef struct {
    int x, y;
    char name[50];
} City;

typedef struct {
    City current;
    City destination;
    int distance;
} Journey;

City map[MAP_SIZE][MAP_SIZE];
Journey journey;

void setup() {
    srand(time(NULL));

    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            City newCity;
            newCity.x = i;
            newCity.y = j;
            newCity.name[0] = 'A' + (i * MAP_SIZE + j) % 26;
            strcpy(newCity.name + 1, "hamlet");
            map[i][j] = newCity;
        }
    }

    int startX, startY;
    int endX, endY;

    do {
        startX = rand() % MAP_SIZE;
        startY = rand() % MAP_SIZE;
    } while (strcmp(map[startX][startY].name, "Start") != 0);

    journey.current = map[startX][startY];

    do {
        endX = rand() % MAP_SIZE;
        endY = rand() % MAP_SIZE;
    } while (strcmp(map[endX][endY].name, "End") != 0);

    journey.destination = map[endX][endY];

    int distance = sqrt(pow(startX - endX, 2) + pow(startY - endY, 2));
    journey.distance = (distance > MAX_DISTANCE) ? MAX_DISTANCE : distance;
}

void print_map() {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c ", map[i][j].name[0]);
        }
        printf("\n");
    }
}

void print_journey() {
    printf("Journey from %s to %s. Distance: %d units.\n", journey.current.name, journey.destination.name, journey.distance);
}

int main() {
    setup();
    print_map();
    print_journey();

    return 0;
}