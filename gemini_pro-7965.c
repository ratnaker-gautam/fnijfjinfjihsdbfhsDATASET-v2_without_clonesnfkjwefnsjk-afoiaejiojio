//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GALAXY_SIZE 100

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    Coordinate position;
    int type; // 0 = star, 1 = planet, 2 = spaceship
} Entity;

Entity galaxy[GALAXY_SIZE][GALAXY_SIZE];

void generate_galaxy() {
    srand(time(NULL));

    for (int i = 0; i < GALAXY_SIZE; i++) {
        for (int j = 0; j < GALAXY_SIZE; j++) {
            galaxy[i][j].position.x = i;
            galaxy[i][j].position.y = j;

            int r = rand() % 100;

            if (r < 10) {
                galaxy[i][j].type = 0; // star
            } else if (r < 20) {
                galaxy[i][j].type = 1; // planet
            } else {
                galaxy[i][j].type = 2; // spaceship
            }
        }
    }
}

void print_galaxy() {
    for (int i = 0; i < GALAXY_SIZE; i++) {
        for (int j = 0; j < GALAXY_SIZE; j++) {
            switch (galaxy[i][j].type) {
                case 0:
                    printf("*");
                    break;
                case 1:
                    printf("O");
                    break;
                case 2:
                    printf("^");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    generate_galaxy();
    print_galaxy();

    return 0;
}