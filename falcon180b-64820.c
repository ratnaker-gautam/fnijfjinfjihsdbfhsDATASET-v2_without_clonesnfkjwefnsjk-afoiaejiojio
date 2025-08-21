//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 100
#define MIN_TEMP -50
#define MAX_TEMP 50

struct Cloud {
    int x;
    int y;
    int size;
    int speed;
    int direction;
};

void init_clouds(struct Cloud clouds[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        clouds[i].x = rand() % 100;
        clouds[i].y = rand() % 100;
        clouds[i].size = rand() % 10 + 1;
        clouds[i].speed = rand() % 5 + 1;
        clouds[i].direction = rand() % 4;
    }
}

void draw_cloud(struct Cloud cloud, int temp) {
    int x = cloud.x;
    int y = cloud.y;
    int size = cloud.size;

    if (temp >= MIN_TEMP && temp <= MAX_TEMP) {
        size = size * 2;
    }

    printf("Cloud at (%d,%d) with size %d\n", x, y, size);
}

void weather_simulation(int temp, struct Cloud clouds[], int count) {
    int i;
    srand(time(NULL));
    init_clouds(clouds, count);

    for (i = 0; i < 100; i++) {
        printf("Weather at time %d:\n", i);
        draw_cloud(clouds[0], temp);
        printf("\n");
        temp = (temp + 1) % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        move_clouds(clouds, count);
    }
}

void move_clouds(struct Cloud clouds[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        clouds[i].x += clouds[i].speed * clouds[i].direction;
        if (clouds[i].x >= 100) {
            clouds[i].x = 0;
        } else if (clouds[i].x < 0) {
            clouds[i].x = 99;
        }
    }
}

int main() {
    int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    struct Cloud clouds[MAX_CLOUDS];
    int count = rand() % MAX_CLOUDS + 1;

    weather_simulation(temp, clouds, count);

    return 0;
}