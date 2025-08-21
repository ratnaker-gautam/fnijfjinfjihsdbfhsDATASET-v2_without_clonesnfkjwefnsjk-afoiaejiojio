//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROCKETS 100

typedef struct {
    int x;
    int y;
    int z;
} Vector3D;

typedef struct {
    char name[50];
    Vector3D position;
    int speed;
} Rocket;

int main() {
    srand(time(NULL));

    int num_rockets = rand() % MAX_ROCKETS + 1;

    Rocket rockets[num_rockets];

    for (int i = 0; i < num_rockets; i++) {
        sprintf(rockets[i].name, "Rocket %d", i+1);
        rockets[i].position.x = rand() % 1000 - 500;
        rockets[i].position.y = rand() % 1000 - 500;
        rockets[i].position.z = rand() % 1000 - 500;
        rockets[i].speed = rand() % 5 + 1;
    }

    for (int i = 0; i < num_rockets; i++) {
        printf("%s is at (%d, %d, %d) with speed %d\n", rockets[i].name, rockets[i].position.x, rockets[i].position.y, rockets[i].position.z, rockets[i].speed);
    }

    for (int i = 0; i < num_rockets; i++) {
        for (int j = i+1; j < num_rockets; j++) {
            if (rockets[i].position.x == rockets[j].position.x &&
                rockets[i].position.y == rockets[j].position.y &&
                rockets[i].position.z == rockets[j].position.z) {
                printf("BOOM!\n");
                break;
            }
        }
    }

    return 0;
}