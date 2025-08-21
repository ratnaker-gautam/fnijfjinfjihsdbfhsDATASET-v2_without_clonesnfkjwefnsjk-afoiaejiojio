//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT '.'
#define WALL '#'
#define EMPTY ' '
#define PACMAN 'P'
#define GHOST 'G'

char board[HEIGHT][WIDTH + 1] = {
    "###################",
    "#.................#",
    "#.#####.#######.#.#",
    "#...#.........#.#.#",
    "###.#.###.###.#.#.#",
    "#...#.#.....#...#.#",
    "#.###.#####.###.#.#",
    "#...............G.#",
    "###################"
};

int pacman_x = 1, pacman_y = 1;
int ghost_x = 8, ghost_y = 7;
int score = 0;

struct termios orig_term, new_term;

void init_terminal() {
    tcgetattr(STDIN_FILENO, &orig_term);
    new_term = orig_term;
    new_term.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_term);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_term);
}

int kbhit() {
    int ch = getch();
    if (ch != 0) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getch() {
    int c;
    struct termios old;
    tcgetattr(STDIN_FILENO, &old);
    struct termios new = old;
    new.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new);
    c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    return c;
}

void draw_board() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", board[i]);
    }
    printf("Score: %d\n", score);
}

void place_pacman() {
    board[pacman_y][pacman_x] = PACMAN;
}

void remove_pacman() {
    board[pacman_y][pacman_x] = EMPTY;
}

void place_ghost() {
    board[ghost_y][ghost_x] = GHOST;
}

void remove_ghost() {
    board[ghost_y][ghost_x] = EMPTY;
}

void move_pacman(char direction) {
    remove_pacman();

    int new_x = pacman_x;
    int new_y = pacman_y;
    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    // Check for walls and update pacman position
    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && board[new_y][new_x] != WALL) {
        pacman_x = new_x;
        pacman_y = new_y;
        if (board[pacman_y][pacman_x] == DOT) {
            score++;
            board[pacman_y][pacman_x] = EMPTY; // Consume dot
        }
    }
    place_pacman();
}

void move_ghost() {
    remove_ghost();
    
    // Move ghost towards pacman (simplified logic)
    if (pacman_x < ghost_x) ghost_x--;
    else if (pacman_x > ghost_x) ghost_x++;
    
    if (pacman_y < ghost_y) ghost_y--;
    else if (pacman_y > ghost_y) ghost_y++;

    place_ghost();
}

int main() {
    init_terminal();
    
    place_pacman();
    place_ghost();
    
    while (1) {
        draw_board();
        if (kbhit()) {
            char input = getch();
            if (input == 'q') break; // Quit
            move_pacman(input);
        }
        move_ghost();

        // Check for game over condition
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            draw_board();
            printf("Game Over! Your score: %d\n", score);
            break;
        }

        usleep(200000); // Slow down the game loop
    }
    
    reset_terminal();
    return 0;
}