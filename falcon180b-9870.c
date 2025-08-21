//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5

enum {
    UP = 1,
    DOWN = 2,
    LEFT = 4,
    RIGHT = 8
};

typedef struct {
    int x, y;
    int direction;
} Vehicle;

void init_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->direction = 0;
}

void move_vehicle(Vehicle *v, int direction) {
    switch (direction) {
        case UP:
            v->y -= SPEED;
            break;
        case DOWN:
            v->y += SPEED;
            break;
        case LEFT:
            v->x -= SPEED;
            break;
        case RIGHT:
            v->x += SPEED;
            break;
    }
}

void draw_vehicle(Vehicle v, char *map) {
    int x = v.x;
    int y = v.y;

    if (v.direction & UP) {
        map[y - 1] = '^';
    } else if (v.direction & DOWN) {
        map[y + 1] = 'v';
    }

    if (v.direction & LEFT) {
        map[x - 1] = '<';
    } else if (v.direction & RIGHT) {
        map[x + 1] = '>';
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicle;
    init_vehicle(&vehicle);

    char map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }

    int score = 0;
    int game_over = 0;

    while (!game_over) {
        system("clear");

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }

        printf("Score: %d\n", score);

        char input[3];
        scanf("%s", input);

        int direction = 0;
        if (input[0] == 'w' || input[0] == 'W') {
            direction |= UP;
        } else if (input[0] =='s' || input[0] == 'S') {
            direction |= DOWN;
        } else if (input[0] == 'a' || input[0] == 'A') {
            direction |= LEFT;
        } else if (input[0] == 'd' || input[0] == 'D') {
            direction |= RIGHT;
        }

        move_vehicle(&vehicle, direction);

        if (map[vehicle.y][vehicle.x] == '#') {
            game_over = 1;
        } else {
            score++;
        }

        draw_vehicle(vehicle, map);
    }

    return 0;
}