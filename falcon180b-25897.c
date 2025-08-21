//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100

typedef struct alien {
    int x, y;
    int speed;
    int direction;
} Alien;

Alien aliens[MAX_ALIENS];

void init_aliens() {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].speed = rand() % 10 + 1;
        aliens[i].direction = rand() % 4;
    }
}

void move_aliens() {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        switch (aliens[i].direction) {
            case 0:
                aliens[i].y -= aliens[i].speed;
                break;
            case 1:
                aliens[i].x += aliens[i].speed;
                break;
            case 2:
                aliens[i].y += aliens[i].speed;
                break;
            case 3:
                aliens[i].x -= aliens[i].speed;
                break;
        }
        if (aliens[i].x < 0 || aliens[i].x >= 100 || aliens[i].y < 0 || aliens[i].y >= 100) {
            aliens[i].direction = rand() % 4;
        }
    }
}

void draw_aliens(char map[100][100]) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        map[aliens[i].x][aliens[i].y] = 'O';
    }
}

int main() {
    srand(time(NULL));
    char map[100][100];
    int x, y, i;
    for (i = 0; i < 100; i++) {
        for (x = 0; x < 100; x++) {
            map[i][x] = '.';
        }
    }
    init_aliens();
    while (1) {
        system("clear");
        for (i = 0; i < 100; i++) {
            for (x = 0; x < 100; x++) {
                if (map[i][x] == '.') {
                    printf("%c", map[i][x]);
                } else {
                    printf("O");
                }
            }
            printf("\n");
        }
        move_aliens();
        draw_aliens(map);
        usleep(100000);
    }
    return 0;
}