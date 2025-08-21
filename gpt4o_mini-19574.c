//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define INITIAL_SCORE 0

char maze[HEIGHT][WIDTH+1] = {
    "###################",
    "#.........#.......#",
    "#.###.###.#####.###",
    "#.................#",
    "#.###.###.###.###.#",
    "#.................#",
    "###.###.###.###.###",
    "#..................#",
    "###.###.#####.###.#",
    "###################"
};

int pac_x, pac_y, score;

void init_game() {
    pac_x = 1;
    pac_y = 1;
    score = INITIAL_SCORE;
    maze[pac_y][pac_x] = '@';
}

void draw_maze() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
}

void update_pacman(int new_x, int new_y) {
    if (maze[new_y][new_x] != '#') { // If it's not a wall
        if (maze[new_y][new_x] == '.') {
            score++; // Increase the score if it is a dot
        }
        maze[pac_y][pac_x] = '.'; // Leave a dot behind
        pac_x = new_x;
        pac_y = new_y;
        maze[pac_y][pac_x] = '@'; // Move Pac-Man
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

int main() {
    init_game();
    int ch;

    while (1) {
        draw_maze();
        if (kbhit()) {
            ch = getchar();
            if (ch == 'w') update_pacman(pac_x, pac_y - 1); // Up
            if (ch == 's') update_pacman(pac_x, pac_y + 1); // Down
            if (ch == 'a') update_pacman(pac_x - 1, pac_y); // Left
            if (ch == 'd') update_pacman(pac_x + 1, pac_y); // Right
            if (ch == 'q') break; // Quit
        }
        usleep(100000); // Sleep for a short while to control game speed
    }

    printf("Game Over! Your Score: %d\n", score);
    return 0;
}