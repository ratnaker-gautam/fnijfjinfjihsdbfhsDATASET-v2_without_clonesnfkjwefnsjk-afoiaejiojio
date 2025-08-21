//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 30
#define PACMAN_X 14
#define PACMAN_Y 23
#define GHOST_COUNT 4
#define GHOST_SPEED 2
#define FRUIT_COUNT 5
#define FRUIT_BONUS 100

char map[HEIGHT][WIDTH] = {
    "########################################",
    "#              #  #        #   #      #",
    "#              #        ###  #   #     #",
    "#              #        #  #  #  #      #",
    "#              #        #  #  #        #",
    "########################################",
    "#                                      #",
    "#      #  ###########################  #",
    "#   ##  #                            #  #",
    "#    #  #                            #  #",
    "#    #  #                            #  #",
    "#      #  ###########################  #",
    "#                                      #",
    "########################################",
    "#  #  #                                  #",
    "#  #  #                                  #",
    "#  #  #  ###############################",
    "#  #  #  #                            #  #",
    "#  #  #  #                            #  #",
    "#  #  #  ###############################",
    "#                                      #",
    "########################################",
    "#                                      #",
    "#           #        #  #  #  #        #",
    "#           #        #  #  #        #  #",
    "#           #        #  #  #        #  #",
    "#           #        #        #        #",
    "########################################"
};

int pacman_x = PACMAN_X;
int pacman_y = PACMAN_Y;
int pacman_dir = 0; // 0-up, 1-right, 2-down, 3-left
int ghosts[GHOST_COUNT][2];
int ghost_dir[GHOST_COUNT];
int fruit_pos[FRUIT_COUNT][2];
int fruit_bonus[FRUIT_COUNT];
int score = 0;
int lives = 3;

void init_game() {
    srand(time(NULL));

    // Initialize ghosts
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i][0] = rand() % (WIDTH - 2) + 1;
        ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
        ghost_dir[i] = rand() % 4;
    }

    // Initialize fruits
    for (int i = 0; i < FRUIT_COUNT; i++) {
        fruit_pos[i][0] = rand() % (WIDTH - 2) + 1;
        fruit_pos[i][1] = rand() % (HEIGHT - 2) + 1;
        fruit_bonus[i] = rand() % 5 + 1;
    }
}

void draw_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman_y && j == pacman_x) {
                printf("O");
            } else if (map[i][j] == '#') {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_pacman() {
    int next_x = pacman_x;
    int next_y = pacman_y;

    switch (pacman_dir) {
        case 0:
            next_y--;
            break;
        case 1:
            next_x++;
            break;
        case 2:
            next_y++;
            break;
        case 3:
            next_x--;
            break;
    }

    if (map[next_y][next_x] != '#') {
        pacman_x = next_x;
        pacman_y = next_y;
    }
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int next_x = ghosts[i][0];
        int next_y = ghosts[i][1];

        switch (ghost_dir[i]) {
            case 0:
                next_y--;
                break;
            case 1:
                next_x++;
                break;
            case 2:
                next_y++;
                break;
            case 3:
                next_x--;
                break;
        }

        if (map[next_y][next_x] != '#' && !(next_x == pacman_x && next_y == pacman_y)) {
            ghosts[i][0] = next_x;
            ghosts[i][1] = next_y;
        } else {
            ghost_dir[i] = rand() % 4;
        }
    }
}

void check_collisions() {
    // Check if Pac-Man ate a fruit
    for (int i = 0; i < FRUIT_COUNT; i++) {
        if (pacman_x == fruit_pos[i][0] && pacman_y == fruit_pos[i][1]) {
            score += fruit_bonus[i];
            fruit_pos[i][0] = -1;
            fruit_pos[i][1] = -1;
        }
    }

    // Check if Pac-Man was caught by a ghost
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (pacman_x == ghosts[i][0] && pacman_y == ghosts[i][1]) {
            lives--;
            pacman_x = PACMAN_X;
            pacman_y = PACMAN_Y;
        }
    }
}

int main() {
    init_game();

    while (lives > 0) {
        draw_map();

        printf("Score: %d\n", score);
        printf("Lives: %d\n", lives);

        // Get input from user
        char input;
        scanf(" %c", &input);

        // Update Pac-Man's direction
        switch (input) {
            case 'w':
                pacman_dir = 0;
                break;
            case 'd':
                pacman_dir = 1;
                break;
            case 's':
                pacman_dir = 2;
                break;
            case 'a':
                pacman_dir = 3;
                break;
        }

        // Move Pac-Man and ghosts
        move_pacman();
        move_ghosts();

        // Check for collisions
        check_collisions();
    }

    printf("Game over! You scored %d points.\n", score);

    return 0;
}