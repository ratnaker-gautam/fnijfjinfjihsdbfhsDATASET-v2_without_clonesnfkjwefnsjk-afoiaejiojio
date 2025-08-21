//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int fuel;
    int score;
} ship;

char *galaxy[10][10];

void init_galaxy() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            galaxy[i][j] = '.';
        }
    }
}

void print_galaxy() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", galaxy[i][j]);
        }
        printf("\n");
    }
}

void move_ship(ship *ship, int dx, int dy) {
    if (ship->fuel > 0) {
        ship->pos.x += dx;
        ship->pos.y += dy;
        ship->fuel--;
        if (galaxy[ship->pos.x][ship->pos.y] == '*') {
            ship->score++;
            galaxy[ship->pos.x][ship->pos.y] = '.';
        }
    }
}

int main() {
    srand(time(NULL));

    ship ship1 = {{5, 5}, 10, 0};

    init_galaxy();
    for (int i = 0; i < 10; i++) {
        galaxy[rand() % 10][rand() % 10] = '*';
    }

    while (ship1.fuel > 0) {
        print_galaxy();
        printf("Score: %d\n", ship1.score);
        printf("Fuel: %d\n", ship1.fuel);
        printf("Move (WASD): ");
        char c = getchar();
        switch (c) {
            case 'w':
                move_ship(&ship1, 0, -1);
                break;
            case 'a':
                move_ship(&ship1, -1, 0);
                break;
            case 's':
                move_ship(&ship1, 0, 1);
                break;
            case 'd':
                move_ship(&ship1, 1, 0);
                break;
        }
    }

    print_galaxy();
    printf("Game over!\n");
    printf("Score: %d\n", ship1.score);

    return 0;
}