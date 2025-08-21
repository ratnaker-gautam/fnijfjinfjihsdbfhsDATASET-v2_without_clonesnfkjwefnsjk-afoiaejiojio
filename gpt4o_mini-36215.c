//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define INITIAL_DOTS 20
#define GHOSTS 3

char board[HEIGHT][WIDTH];
int pac_x, pac_y;
int dots_remaining;
int ghost_positions[GHOSTS][2];
int shape_modifiers[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};

void init_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = ' ';
        }
    }
}

void spawn_walls() {
    for (int y = 0; y < HEIGHT; y++) {
        board[y][0] = '#';
        board[y][WIDTH - 1] = '#';
    }
    for (int x = 0; x < WIDTH; x++) {
        board[0][x] = '#';
        board[HEIGHT - 1][x] = '#';
    }
}

void place_dots() {
    while (dots_remaining > 0) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;

        if (board[y][x] == ' ' && !(x == pac_x && y == pac_y)) {
            board[y][x] = '.';
            dots_remaining--;
        }
    }
}

void place_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        do {
            ghost_positions[i][0] = rand() % (WIDTH - 2) + 1;
            ghost_positions[i][1] = rand() % (HEIGHT - 2) + 1;
        } while (board[ghost_positions[i][1]][ghost_positions[i][0]] != ' ');
    }
}

void display_board() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pac_x && y == pac_y) {
                printf("P");
            } else if (board[y][x] == '.') {
                printf(".");
            } else if (board[y][x] == '#') {
                printf("#");
            } else {
                bool ghost_displayed = false;
                for (int i = 0; i < GHOSTS; i++) {
                    if (ghost_positions[i][0] == x && ghost_positions[i][1] == y) {
                        printf("G");
                        ghost_displayed = true;
                        break;
                    }
                }
                if (!ghost_displayed) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Dots remaining: %d\n", dots_remaining);
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_pacman(char move) {
    int new_x = pac_x, new_y = pac_y;

    if (move == 'w') new_y--;
    else if (move == 's') new_y++;
    else if (move == 'a') new_x--;
    else if (move == 'd') new_x++;

    if (new_x < 1 || new_x >= WIDTH - 1 || new_y < 1 || new_y >= HEIGHT - 1) {
        return; // invalid move
    }

    if (board[new_y][new_x] == '.') {
        dots_remaining--;
    }

    pac_x = new_x;
    pac_y = new_y;
}

bool check_ghost_collision() {
    for (int i = 0; i < GHOSTS; i++) {
        if (ghost_positions[i][0] == pac_x && ghost_positions[i][1] == pac_y) {
            return true; // collision with a ghost
        }
    }
    return false;
}

void move_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int direction = rand() % 4;
        int new_x = ghost_positions[i][0] + shape_modifiers[direction][0];
        int new_y = ghost_positions[i][1] + shape_modifiers[direction][1];

        if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1) {
            ghost_positions[i][0] = new_x;
            ghost_positions[i][1] = new_y;
        }
    }
}

int main() {
    srand(time(0));
    pac_x = WIDTH / 2;
    pac_y = HEIGHT / 2;
    dots_remaining = INITIAL_DOTS;

    init_board();
    spawn_walls();
    place_dots();
    place_ghosts();

    while (dots_remaining > 0) {
        display_board();
        char move = getch();
        move_pacman(move);
        move_ghosts();

        if (check_ghost_collision()) {
            printf("Game Over! You were caught by a ghost!\n");
            break;
        }
    }

    if (dots_remaining == 0) {
        printf("Congratulations! You've collected all the dots!\n");
    }

    return 0;
}