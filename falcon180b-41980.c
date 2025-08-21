//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 1000
#define MAX_RAINDROPS 10000
#define WIDTH 100
#define HEIGHT 50

typedef struct {
    int x, y;
    int size;
} Cloud;

typedef struct {
    int x, y;
    int size;
    int life;
} Raindrop;

Cloud clouds[MAX_CLOUDS];
Raindrop raindrops[MAX_RAINDROPS];
int cloud_count = 0;
int raindrop_count = 0;

void init_clouds() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % WIDTH;
        clouds[i].y = rand() % HEIGHT;
        clouds[i].size = rand() % 10 + 1;
    }
}

void draw_cloud(Cloud cloud) {
    for (int i = 0; i < cloud.size; i++) {
        for (int j = 0; j < cloud.size; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void simulate_clouds() {
    for (int i = 0; i < cloud_count; i++) {
        clouds[i].x++;
        if (clouds[i].x >= WIDTH) {
            clouds[i].x = 0;
        }
        clouds[i].y++;
        if (clouds[i].y >= HEIGHT) {
            clouds[i].y = 0;
        }
    }
}

void init_raindrops() {
    for (int i = 0; i < MAX_RAINDROPS; i++) {
        raindrops[i].x = -1;
    }
}

void spawn_raindrop(Cloud cloud) {
    for (int i = 0; i < cloud.size; i++) {
        for (int j = 0; j < cloud.size; j++) {
            if (raindrop_count < MAX_RAINDROPS) {
                raindrops[raindrop_count].x = cloud.x + i;
                raindrops[raindrop_count].y = cloud.y + j;
                raindrops[raindrop_count].size = 1;
                raindrops[raindrop_count].life = rand() % 50 + 1;
                raindrop_count++;
            }
        }
    }
}

void simulate_raindrops() {
    for (int i = 0; i < raindrop_count; i++) {
        raindrops[i].y++;
        if (raindrops[i].y >= HEIGHT) {
            raindrops[i].y = 0;
        }
        raindrops[i].life--;
        if (raindrops[i].life <= 0) {
            raindrops[i].x = -1;
            raindrops[i].y = -1;
            raindrops[i].size = 0;
            raindrops[i].life = 0;
            raindrop_count--;
        }
    }
}

int main() {
    init_clouds();
    init_raindrops();

    while (1) {
        system("clear");
        for (int i = 0; i < cloud_count; i++) {
            draw_cloud(clouds[i]);
        }
        for (int i = 0; i < raindrop_count; i++) {
            printf(".");
        }
        printf("\n");
        simulate_clouds();
        simulate_raindrops();
        usleep(100000);
    }

    return 0;
}