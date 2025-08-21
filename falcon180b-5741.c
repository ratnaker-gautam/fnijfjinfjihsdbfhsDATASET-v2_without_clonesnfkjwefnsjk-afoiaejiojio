//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define NUM_ROBOTS 3

typedef struct {
    int x;
    int y;
    int dir;
    int speed;
} Robot;

void init_robot(Robot *r, int x, int y, int dir, int speed) {
    r->x = x;
    r->y = y;
    r->dir = dir;
    r->speed = speed;
}

void move_robot(Robot *r) {
    switch(r->dir) {
        case 0:
            r->y++;
            break;
        case 1:
            r->x++;
            break;
        case 2:
            r->y--;
            break;
        case 3:
            r->x--;
            break;
    }
}

int main() {
    srand(time(NULL));

    int map[HEIGHT][WIDTH];
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }

    Robot robots[NUM_ROBOTS];
    for(int i=0; i<NUM_ROBOTS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        while(map[x][y]!= 0) {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        }
        init_robot(&robots[i], x, y, rand() % 4, rand() % 3 + 1);
    }

    while(1) {
        system("clear");
        for(int i=0; i<HEIGHT; i++) {
            for(int j=0; j<WIDTH; j++) {
                if(map[i][j] == 0) {
                    printf(" ");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }

        for(int i=0; i<NUM_ROBOTS; i++) {
            move_robot(&robots[i]);

            int x = robots[i].x;
            int y = robots[i].y;

            if(x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
                init_robot(&robots[i], rand() % HEIGHT, rand() % WIDTH, rand() % 4, rand() % 3 + 1);
            } else if(map[x][y] == 0) {
                map[x][y] = 1;
            }
        }

        usleep(100000);
    }

    return 0;
}