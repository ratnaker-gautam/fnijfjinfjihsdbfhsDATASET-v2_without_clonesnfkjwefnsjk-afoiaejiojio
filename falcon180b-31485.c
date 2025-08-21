//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 30
#define MAX_CLOUDS 20

typedef struct {
    int x, y;
    int speed;
    int direction;
} Cloud;

Cloud clouds[MAX_CLOUDS];
int num_clouds = 0;

void init_clouds() {
    srand(time(NULL));
    for (int i = 0; i < num_clouds; i++) {
        clouds[i].x = rand() % WIDTH;
        clouds[i].y = rand() % HEIGHT;
        clouds[i].speed = rand() % 5 + 1;
        clouds[i].direction = rand() % 2 * 2 - 1;
    }
}

void draw_cloud(Cloud cloud) {
    for (int i = 0; i < cloud.speed; i++) {
        int x = cloud.x + i * cloud.direction;
        int y = cloud.y;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            printf(".");
        }
    }
}

void draw_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        draw_cloud(clouds[i]);
        printf("\n");
    }
}

void move_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        clouds[i].x += clouds[i].direction;
        if (clouds[i].x >= WIDTH || clouds[i].x < 0) {
            clouds[i].direction = -clouds[i].direction;
        }
        clouds[i].y += clouds[i].speed;
        if (clouds[i].y >= HEIGHT || clouds[i].y < 0) {
            clouds[i].speed = -clouds[i].speed;
            clouds[i].y += clouds[i].speed;
        }
    }
}

int main() {
    init_clouds();

    while (1) {
        system("clear");
        draw_clouds();
        move_clouds();
        usleep(100000);
    }

    return 0;
}