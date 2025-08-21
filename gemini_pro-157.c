//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 28
#define HEIGHT 31

char map[HEIGHT][WIDTH] = {
    "############################",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "#              X           .#",
    "#        X                .#",
    "#######XX#######XXXXX#######",
    "#                        .#",
    "#                        .#",
    "#      X                  .#",
    "#                        .#",
    "#    X                    .#",
    "#                        .#",
    "#                        .#",
    "#                        .#",
    "############################"
};

struct Player {
    int x;
    int y;
    int lives;
};

struct Player player = {1, 1, 3};

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (map[player.y + dy][player.x + dx] != '#') {
        player.x += dx;
        player.y += dy;
    }
}

int main() {
    while (player.lives > 0) {
        draw_map();

        char input = getchar();

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                return 0;
        }
    }

    printf("Game over!\n");
    return 0;
}