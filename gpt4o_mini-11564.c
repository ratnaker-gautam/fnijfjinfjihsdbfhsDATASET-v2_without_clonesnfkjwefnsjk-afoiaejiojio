//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#     #       #   #",
    "# ### # ##### # # #",
    "#     #       #   #",
    "##### # ##### ### #",
    "#       #         #",
    "# ### # ##### ### #",
    "#   #         #   #",
    "# ### ######### ###",
    "###################"
};

int pacman_x = 1;
int pacman_y = 1;
int score = 0;

struct termios original_termios;

void init_terminal() {
    tcgetattr(STDIN_FILENO, &original_termios);
    struct termios new_termios = original_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
}

int get_key() {
    int c;
    c = getchar();
    return c;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman_y && j == pacman_x) {
                printf("P");
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void update_pacman(int new_x, int new_y) {
    if (maze[new_y][new_x] != '#') {
        if (maze[new_y][new_x] == ' ') {
            score++;
            maze[new_y][new_x] = '.';
        }
        pacman_x = new_x;
        pacman_y = new_y;
    }
}

int main() {
    init_terminal();
    atexit(reset_terminal);

    maze[1][1] = '.'; // Mark starting position as path
    
    while (1) {
        draw();
        int key = get_key();
        
        if (key == 'q') break; // Quit the game
        
        switch (key) {
            case 'w': update_pacman(pacman_x, pacman_y - 1); break; // Move up
            case 's': update_pacman(pacman_x, pacman_y + 1); break; // Move down
            case 'a': update_pacman(pacman_x - 1, pacman_y); break; // Move left
            case 'd': update_pacman(pacman_x + 1, pacman_y); break; // Move right
            default: break;
        }
    }

    return 0;
}