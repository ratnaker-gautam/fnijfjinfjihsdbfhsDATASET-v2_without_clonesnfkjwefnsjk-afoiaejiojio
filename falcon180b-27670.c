//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 100
#define MAX_ALIENS 1000

struct Alien {
    int x, y;
    int speed;
    int direction;
    int alive;
};

void initializeAlien(struct Alien *alien) {
    alien->x = rand() % 50 + 1;
    alien->y = rand() % 25 + 1;
    alien->speed = rand() % 10 + 1;
    alien->direction = rand() % 4;
    alien->alive = 1;
}

void drawAlien(struct Alien alien) {
    int x = alien.x;
    int y = alien.y;
    int speed = alien.speed;
    int direction = alien.direction;

    switch(direction) {
        case 0: // Up
            y -= speed;
            break;
        case 1: // Right
            x += speed;
            break;
        case 2: // Down
            y += speed;
            break;
        case 3: // Left
            x -= speed;
            break;
    }

    if(x >= 0 && x < 50 && y >= 0 && y < 25) {
        printf("*");
    }
}

int main() {
    srand(time(NULL));

    int tries = 0;
    int aliensLeft = MAX_ALIENS;

    struct Alien aliens[MAX_ALIENS];

    for(int i = 0; i < MAX_ALIENS; i++) {
        initializeAlien(&aliens[i]);
    }

    while(aliensLeft > 0) {
        for(int i = 0; i < MAX_ALIENS; i++) {
            if(aliens[i].alive) {
                drawAlien(aliens[i]);
            }
        }

        for(int i = 0; i < MAX_ALIENS; i++) {
            if(aliens[i].alive) {
                aliens[i].x += aliens[i].speed;

                if(aliens[i].x < 0 || aliens[i].x > 49 || aliens[i].y < 0 || aliens[i].y > 24) {
                    aliens[i].alive = 0;
                    aliensLeft--;
                }
            }
        }

        tries++;

        if(tries == MAX_TRIES) {
            printf("Invasion successful!\n");
            break;
        }
    }

    return 0;
}