//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int x, y;
    int direction;
    int speed;
} Player;

void initializePlayers(Player *players) {
    for (int i = 0; i < MAX_Players; i++) {
        players[i].x = rand() % 1000;
        players[i].y = rand() % 1000;
        players[i].direction = rand() % 4;
        players[i].speed = rand() % 5 + 1;
    }
}

void movePlayers(Player *players) {
    for (int i = 0; i < MAX_Players; i++) {
        switch (players[i].direction) {
            case 0:
                players[i].x++;
                break;
            case 1:
                players[i].y++;
                break;
            case 2:
                players[i].x--;
                break;
            case 3:
                players[i].y--;
                break;
        }

        players[i].x = (players[i].x + players[i].speed) % 1000;
        players[i].y = (players[i].y + players[i].speed) % 1000;
    }
}

int main() {
    Player players[MAX_Players];
    initializePlayers(players);

    for (int i = 0; i < 10; i++) {
        movePlayers(players);
    }

    for (int i = 0; i < MAX_Players; i++) {
        printf("%s is at (%d, %d)\n", players[i].name, players[i].x, players[i].y);
    }

    return 0;
}