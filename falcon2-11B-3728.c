//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROCKETS 100

typedef struct {
    int id;
    int x_position;
    int y_position;
    int velocity;
} Rocket;

int main() {
    srand(time(NULL));
    Rocket rockets[MAX_ROCKETS];
    int num_rockets = MAX_ROCKETS;

    printf("Welcome to the Space Adventure!n");
    printf("There are %d rockets in orbit around the planet.\n", num_rockets);

    for (int i = 0; i < num_rockets; i++) {
        rockets[i].id = i;
        rockets[i].x_position = rand() % 1000;
        rockets[i].y_position = rand() % 1000;
        rockets[i].velocity = rand() % 10;
    }

    while (num_rockets > 0) {
        for (int i = 0; i < num_rockets; i++) {
            printf("%d: (%d, %d) with velocity %d\n",
                    rockets[i].id,
                    rockets[i].x_position,
                    rockets[i].y_position,
                    rockets[i].velocity);
        }

        printf("The rockets are moving in their orbits...\n");

        for (int i = 0; i < num_rockets; i++) {
            int new_x_position = rockets[i].x_position + (int) (rand() % 10);
            int new_y_position = rockets[i].y_position + (int) (rand() % 10);
            rockets[i].x_position = new_x_position;
            rockets[i].y_position = new_y_position;
        }

        printf("The rockets are in new positions: ");
        for (int i = 0; i < num_rockets; i++) {
            printf("%d, ", rockets[i].x_position);
        }
        printf("\n");

        if (num_rockets > 0) {
            for (int i = 0; i < num_rockets; i++) {
                if (rockets[i].x_position < 0 || rockets[i].x_position > 1000) {
                    num_rockets--;
                    printf("Rocket %d crashed into the planet.\n", rockets[i].id);
                }
            }
        }

        printf("There are %d rockets in orbit around the planet.\n", num_rockets);
    }

    return 0;
}