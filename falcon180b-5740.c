//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Alien;

void initialize_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % 50;
        aliens[i].y = rand() % 30;
        aliens[i].speed = rand() % 10 + 1;
        aliens[i].direction = rand() % 2;
    }
}

void move_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].direction == 0) {
            aliens[i].y++;
        } else {
            aliens[i].y--;
        }

        if (aliens[i].y >= 30) {
            aliens[i].direction = 0;
        } else if (aliens[i].y <= 0) {
            aliens[i].direction = 1;
        }

        aliens[i].x += aliens[i].speed * aliens[i].direction;

        if (aliens[i].x >= 50) {
            aliens[i].x = 0;
        } else if (aliens[i].x < 0) {
            aliens[i].x = 49;
        }
    }
}

void draw_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        printf("@");
    }
}

int main() {
    srand(time(NULL));

    Alien aliens[MAX_ALIENS];
    int num_aliens = rand() % MAX_ALIENS + 1;

    initialize_aliens(aliens, num_aliens);

    while (1) {
        system("clear");
        draw_aliens(aliens, num_aliens);
        printf("\n");

        move_aliens(aliens, num_aliens);

        for (int i = 0; i < num_aliens; i++) {
            if (aliens[i].y == 0 && aliens[i].x == 0) {
                printf("Invasion successful!\n");
                return 0;
            }
        }

        usleep(100000);
    }

    return 0;
}