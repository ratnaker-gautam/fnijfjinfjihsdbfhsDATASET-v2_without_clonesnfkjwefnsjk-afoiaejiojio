//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define MAX_ALIEN_SPACESHIPS 1000

typedef struct alien_spaceship {
    int x;
    int y;
    int speed;
    int direction;
} alien_spaceship;

int main() {
    srand(time(NULL));

    int n_alien_spaceships = rand() % MAX_ALIEN_SPACESHIPS + 1;
    alien_spaceship alien_spaceships[n_alien_spaceships];

    for (int i = 0; i < n_alien_spaceships; i++) {
        alien_spaceships[i].x = rand() % N;
        alien_spaceships[i].y = rand() % N;
        alien_spaceships[i].speed = rand() % 10 + 1;
        alien_spaceships[i].direction = rand() % 4;
    }

    int t = 0;

    while (t < N) {
        for (int i = 0; i < n_alien_spaceships; i++) {
            switch (alien_spaceships[i].direction) {
                case 0:
                    alien_spaceships[i].y -= alien_spaceships[i].speed;
                    break;
                case 1:
                    alien_spaceships[i].x += alien_spaceships[i].speed;
                    break;
                case 2:
                    alien_spaceships[i].y += alien_spaceships[i].speed;
                    break;
                case 3:
                    alien_spaceships[i].x -= alien_spaceships[i].speed;
                    break;
            }

            if (alien_spaceships[i].x < 0 || alien_spaceships[i].x >= N || alien_spaceships[i].y < 0 || alien_spaceships[i].y >= N) {
                alien_spaceships[i].direction = rand() % 4;
            }
        }

        t++;
    }

    int n_collisions = 0;

    for (int i = 0; i < n_alien_spaceships; i++) {
        for (int j = i + 1; j < n_alien_spaceships; j++) {
            if (alien_spaceships[i].x == alien_spaceships[j].x && alien_spaceships[i].y == alien_spaceships[j].y) {
                n_collisions++;
            }
        }
    }

    printf("Number of collisions: %d\n", n_collisions);

    return 0;
}