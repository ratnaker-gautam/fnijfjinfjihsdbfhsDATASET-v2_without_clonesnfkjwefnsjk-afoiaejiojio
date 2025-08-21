//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int speed;
    int dir;
} car;

#define MAP_WIDTH 100
#define MAP_HEIGHT 50

car cars[100];
int map[MAP_WIDTH][MAP_HEIGHT];

void init_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = 0;
        }
    }
}

void init_cars() {
    for (int i = 0; i < 100; i++) {
        cars[i].pos.x = rand() % MAP_WIDTH;
        cars[i].pos.y = rand() % MAP_HEIGHT;
        cars[i].speed = rand() % 10 + 1;
        cars[i].dir = rand() % 4;
    }
}

void update_map() {
    for (int i = 0; i < 100; i++) {
        map[cars[i].pos.x][cars[i].pos.y] = 0;
    }
    for (int i = 0; i < 100; i++) {
        int nx = cars[i].pos.x;
        int ny = cars[i].pos.y;
        switch (cars[i].dir) {
            case 0:
                ny--;
                break;
            case 1:
                nx++;
                break;
            case 2:
                ny++;
                break;
            case 3:
                nx--;
                break;
        }
        if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT) {
            cars[i].dir = rand() % 4;
        } else if (map[nx][ny] != 0) {
            cars[i].dir = rand() % 4;
        } else {
            cars[i].pos.x = nx;
            cars[i].pos.y = ny;
            map[nx][ny] = 1;
        }
    }
}

void draw_map() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[j][i] ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_map();
    init_cars();
    while (1) {
        update_map();
        draw_map();
#ifdef _WIN32
        Sleep(100);
#else
        usleep(100000);
#endif
    }
    return 0;
}