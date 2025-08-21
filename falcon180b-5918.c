//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} point;

point player;
int player_x, player_y;
int map[20][20];

void generate_map() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            map[i][j] = rand() % 2;
        }
    }
}

void print_map() {
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            if (map[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void move(int dx, int dy) {
    if (map[player.x + dx][player.y + dy] == 0) {
        player.x += dx;
        player.y += dy;
        player_x += dx;
        player_y += dy;
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    player.x = 0;
    player.y = 0;
    player_x = 0;
    player_y = 0;

    while (1) {
        system("clear");
        print_map();
        printf("Player position: (%d, %d)\n", player_x, player_y);

        char key = getchar();

        if (key == 'w' || key == 'W') {
            move(0, -1);
        } else if (key =='s' || key == 'S') {
            move(0, 1);
        } else if (key == 'a' || key == 'A') {
            move(-1, 0);
        } else if (key == 'd' || key == 'D') {
            move(1, 0);
        }
    }

    return 0;
}