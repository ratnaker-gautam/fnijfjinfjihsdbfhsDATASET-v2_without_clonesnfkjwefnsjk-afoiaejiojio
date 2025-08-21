//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define RADIUS 3
#define DEG2RAD (M_PI/180.0)

enum {
    UP = 1,
    DOWN,
    LEFT,
    RIGHT
};

typedef struct {
    int x, y;
    int dir;
    int speed;
} Vehicle;

void init_screen() {
    system("clear");
    printf("+------------------------+\n");
    for(int i=0; i<HEIGHT; i++) {
        printf("|");
        for(int j=0; j<WIDTH; j++) {
            printf(" ");
        }
        printf("|\n");
    }
    printf("+------------------------+\n");
}

void draw_vehicle(Vehicle v) {
    int x = v.x;
    int y = v.y;
    int dir = v.dir;
    int speed = v.speed;

    switch(dir) {
        case UP:
            printf("^");
            break;
        case DOWN:
            printf("v");
            break;
        case LEFT:
            printf("<");
            break;
        case RIGHT:
            printf(">");
            break;
    }
}

int main() {
    srand(time(NULL));

    Vehicle v = {
       .x = rand()%WIDTH,
       .y = rand()%HEIGHT,
       .dir = rand()%4,
       .speed = SPEED
    };

    init_screen();

    while(1) {
        system("clear");
        init_screen();
        draw_vehicle(v);

        if(v.dir == UP && v.y > 0) {
            v.y--;
        } else if(v.dir == DOWN && v.y < HEIGHT-1) {
            v.y++;
        } else if(v.dir == LEFT && v.x > 0) {
            v.x--;
        } else if(v.dir == RIGHT && v.x < WIDTH-1) {
            v.x++;
        }

        usleep(10000);
    }

    return 0;
}