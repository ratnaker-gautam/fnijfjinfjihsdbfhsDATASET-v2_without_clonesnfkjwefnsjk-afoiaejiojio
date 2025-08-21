//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10
#define TREASURES 3
#define DRAGONS 2

char maze[HEIGHT][WIDTH];
int knight_x, knight_y;
int treasures_collected = 0;

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze[i][j] = '#'; // wall
            } else {
                maze[i][j] = ' '; // empty space
            }
        }
    }
    
    // Place treasures
    for (int i = 0; i < TREASURES; i++) {
        int x, y;
        do {
            x = rand() % (HEIGHT - 2) + 1;
            y = rand() % (WIDTH - 2) + 1;
        } while (maze[x][y] != ' ');
        maze[x][y] = 'T'; // treasure
    }

    // Place dragons
    for (int i = 0; i < DRAGONS; i++) {
        int x, y;
        do {
            x = rand() % (HEIGHT - 2) + 1;
            y = rand() % (WIDTH - 2) + 1;
        } while (maze[x][y] != ' ');
        maze[x][y] = 'D'; // dragon
    }
    
    // Place the knight
    knight_x = HEIGHT / 2;
    knight_y = WIDTH / 2;
    maze[knight_x][knight_y] = 'K'; // knight
}

void print_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
    printf("Treasures collected: %d\n", treasures_collected);
}

int get_char() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_knight(int dx, int dy) {
    int new_x = knight_x + dx;
    int new_y = knight_y + dy;

    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH && maze[new_x][new_y] != '#') {
        if (maze[new_x][new_y] == 'T') {
            treasures_collected++;
        } else if (maze[new_x][new_y] == 'D') {
            printf("A dragon has caught you! Game Over.\n");
            exit(0);
        }

        maze[knight_x][knight_y] = ' '; // clear old position
        knight_x = new_x;
        knight_y = new_y;
        maze[knight_x][knight_y] = 'K'; // update new position
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();
    
    while (1) {
        print_maze();
        char input = get_char();
        if (input == 'w') move_knight(-1, 0); // Up
        else if (input == 's') move_knight(1, 0); // Down
        else if (input == 'a') move_knight(0, -1); // Left
        else if (input == 'd') move_knight(0, 1); // Right
        else if (input == 'q') break; // Quit
    }

    printf("Thanks for playing! You collected %d treasures.\n", treasures_collected);
    return 0;
}