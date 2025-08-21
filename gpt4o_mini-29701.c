//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#.........#.......#",
    "#.#######.#.#####.#",
    "#.#.......#.#...#.#",
    "#.#.#####.#.###.#.#",
    "#.#.#...#.#.....#.#",
    "#.#.#.#.#.#####.#.#",
    "#.#.#.#.#.......#.#",
    "#.###.#.#####.###.#",
    "###################"
};

int player_x, player_y;
int ghost_x[MAX_GHOSTS], ghost_y[MAX_GHOSTS];
int ghost_count = 3;
int score = 0;
int game_over = 0;

struct termios orig_termios;

void reset_terminal_mode() {
    tcsetattr(0, TCSANOW, &orig_termios);
}

void set_conio_terminal_mode() {
    struct termios new_termios;
    tcgetattr(0, &orig_termios);
    new_termios = orig_termios;
    new_termios.c_lflag &= ~ICANON;
    new_termios.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &new_termios);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(0, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~ICANON & ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    ungetc(ch, stdin);
    return ch;
}

void initialize_game() {
    player_x = 1;
    player_y = 1;
    for (int i = 0; i < ghost_count; i++) {
        ghost_x[i] = rand() % (HEIGHT - 2) + 1;
        ghost_y[i] = rand() % (WIDTH - 2) + 1;
    }
}

void print_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    if (maze[new_x][new_y] != '#') {
        player_x = new_x;
        player_y = new_y;

        if (maze[player_x][player_y] == '.') {
            maze[player_x][player_y] = ' ';
            score++;
        }
    }
}

void move_ghosts() {
    for (int i = 0; i < ghost_count; i++) {
        int direction = rand() % 4;
        int new_x = ghost_x[i], new_y = ghost_y[i];

        if (direction == 0 && maze[new_x - 1][new_y] != '#') new_x--;
        if (direction == 1 && maze[new_x + 1][new_y] != '#') new_x++;
        if (direction == 2 && maze[new_x][new_y - 1] != '#') new_y--;
        if (direction == 3 && maze[new_x][new_y + 1] != '#') new_y++;

        ghost_x[i] = new_x;
        ghost_y[i] = new_y;

        //Check for collision with player
        if (player_x == ghost_x[i] && player_y == ghost_y[i]) {
            game_over = 1;
        }
    }
}

int main() {
    set_conio_terminal_mode();
    atexit(reset_terminal_mode);
    initialize_game();

    while (!game_over) {
        print_maze();
        if (kbhit()) {
            char move = getchar();
            switch (move) {
                case 'w': move_player(-1, 0); break; // Up
                case 's': move_player(1, 0); break;  // Down
                case 'a': move_player(0, -1); break; // Left
                case 'd': move_player(0, 1); break;  // Right
            }
        }
        move_ghosts();
        usleep(200000);
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}