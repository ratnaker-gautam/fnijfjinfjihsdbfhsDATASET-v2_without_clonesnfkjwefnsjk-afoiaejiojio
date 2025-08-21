//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#........#.......#",
    "#.#####..#..#.#..#",
    "#.#   #.#..#.#..#.",
    "#.# # #.######..#.#",
    "#...#......#.....#",
    "###.######.######.#",
    "#........#.......#",
    "###################",
    "#...............#.",
};

int pacman_x = 1, pacman_y = 1;
int score = 0;

void draw_maze() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", maze[y]);
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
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

void move_pacman(char direction) {
    int new_x = pacman_x;
    int new_y = pacman_y;

    if (direction == 'w') new_y--; // Up
    if (direction == 's') new_y++; // Down
    if (direction == 'a') new_x--; // Left
    if (direction == 'd') new_x++; // Right

    if (maze[new_y][new_x] != '#') {
        if (maze[new_y][new_x] == '.') {
            score++;
        }
        maze[pacman_y][pacman_x] = '.'; // become food
        pacman_x = new_x;
        pacman_y = new_y;
        maze[pacman_y][pacman_x] = 'C'; // C for Pac-Man
    }
}

int main() {
    maze[pacman_y][pacman_x] = 'C'; // Initialize Pac-Man position

    while (1) {
        draw_maze();
        
        if (kbhit()) {
            char input = getch();
            if (input == 'q') {
                break; // Quit game
            }
            move_pacman(input);
        }
        usleep(100000); // Delay to control the speed of the game
    }

    return 0;
}