//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH] = {
    "####################",
    "#....#........#...#",
    "#.##.#.####.##.#.#.#",
    "#........#....#...#",
    "#.##.#####.##.###.#.#",
    "#..#........#....#.#",
    "##.######.########.#",
    "#..#............#..#",
    "#.###.###.######.#.#",
    "####################"
};

int pacmanX = 1, pacmanY = 1;
int ghostX = 18, ghostY = 8;
int score = 0;
int gameOver = 0;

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

int kbhit(void) {
    struct termios oldt;
    tcgetattr(0, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    
    int ch;
    int oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacmanY && j == pacmanX) {
                printf("P");
            } else if (i == ghostY && j == ghostX) {
                printf("G");
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void updateGhostPosition() {
    if (ghostY > pacmanY) ghostY--;
    else if (ghostY < pacmanY) ghostY++;
    if (ghostX > pacmanX) ghostX--;
    else if (ghostX < pacmanX) ghostX++;
}

void checkCollision() {
    if (pacmanX == ghostX && pacmanY == ghostY) {
        gameOver = 1;
    }
}

int main() {
    set_conio_terminal_mode();
    atexit(reset_terminal_mode);
    
    printf("Welcome to the Pac-Man Clone! Use WASD to move (or q to quit).\n");
    
    while (!gameOver) {
        draw();
        if (kbhit()) {
            char c = getchar();
            if (c == 'w' && maze[pacmanY - 1][pacmanX] != '#') {
                pacmanY--;
            } else if (c == 's' && maze[pacmanY + 1][pacmanX] != '#') {
                pacmanY++;
            } else if (c == 'a' && maze[pacmanY][pacmanX - 1] != '#') {
                pacmanX--;
            } else if (c == 'd' && maze[pacmanY][pacmanX + 1] != '#') {
                pacmanX++;
            } else if (c == 'q') {
                break;
            }

            if (maze[pacmanY][pacmanX] == '.') {
                score++;
                maze[pacmanY][pacmanX] = ' ';
            }
        }
        updateGhostPosition();
        checkCollision();
        usleep(150000); // control the game speed
    }

    if (gameOver) {
        printf("Game Over! Final Score: %d\n", score);
    }
    
    return 0;
}