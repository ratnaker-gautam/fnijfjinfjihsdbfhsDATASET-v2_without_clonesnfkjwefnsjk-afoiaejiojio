//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 36
#define PACMAN_X 14
#define PACMAN_Y 23
#define GHOST_COUNT 4

char map[MAP_HEIGHT][MAP_WIDTH] = {
    "#############################",
    "#                            #",
    "#     ########   ########     #",
    "#     #        #        #     #",
    "# ### # ###### # ###### # ### #",
    "# #   #   #    #    #   #   # #",
    "# #   #   #    #    #   #   # #",
    "# #   #   #    #    #   #   # #",
    "# #   #   #    #    #   #   # #",
    "# #   #   #  ##  #   #   #   # #",
    "# #   #   #  ##  #   #   #   # #",
    "# #   #   #  ##  #   #   #   # #",
    "# #   #   #  ##  #   #   #   # #",
    "# #   #   ###### ######   #   # #",
    "# #   #                        # #",
    "# ### ######################## ### #",
    "#                            #",
    "#############################"
};

typedef struct {
    int x;
    int y;
    int direction;
} Pacman;

typedef struct {
    int x;
    int y;
    int direction;
} Ghost;

Pacman pacman = {PACMAN_X, PACMAN_Y, 0};
Ghost ghosts[GHOST_COUNT] = {
    {12, 14, 0},
    {16, 14, 0},
    {14, 16, 0},
    {14, 18, 0}
};

void draw_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (pacman.x == x && pacman.y == y) {
                printf("P");
            } else if (ghosts[0].x == x && ghosts[0].y == y) {
                printf("G");
            } else if (ghosts[1].x == x && ghosts[1].y == y) {
                printf("G");
            } else if (ghosts[2].x == x && ghosts[2].y == y) {
                printf("G");
            } else if (ghosts[3].x == x && ghosts[3].y == y) {
                printf("G");
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void move_pacman(int direction) {
    switch (direction) {
        case 0: // up
            if (map[pacman.y - 1][pacman.x] != '#') {
                pacman.y--;
            }
            break;
        case 1: // right
            if (map[pacman.y][pacman.x + 1] != '#') {
                pacman.x++;
            }
            break;
        case 2: // down
            if (map[pacman.y + 1][pacman.x] != '#') {
                pacman.y++;
            }
            break;
        case 3: // left
            if (map[pacman.y][pacman.x - 1] != '#') {
                pacman.x--;
            }
            break;
    }
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: // up
                if (map[ghosts[i].y - 1][ghosts[i].x] != '#') {
                    ghosts[i].y--;
                }
                break;
            case 1: // right
                if (map[ghosts[i].y][ghosts[i].x + 1] != '#') {
                    ghosts[i].x++;
                }
                break;
            case 2: // down
                if (map[ghosts[i].y + 1][ghosts[i].x] != '#') {
                    ghosts[i].y++;
                }
                break;
            case 3: // left
                if (map[ghosts[i].y][ghosts[i].x - 1] != '#') {
                    ghosts[i].x--;
                }
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        draw_map();

        int direction = getchar();
        move_pacman(direction);
        move_ghosts();
    }

    return 0;
}