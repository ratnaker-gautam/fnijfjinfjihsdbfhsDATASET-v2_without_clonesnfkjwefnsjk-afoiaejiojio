//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char board[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1;
int ghost_x = WIDTH - 2, ghost_y = HEIGHT - 2;
int score = 0;

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = '#'; // wall
            } else {
                board[i][j] = '.'; // dot
            }
        }
    }
    board[pacman_y][pacman_x] = 'P'; // Pac-Man
    board[ghost_y][ghost_x] = 'G'; // Ghost
}

void draw_board() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int get_key_press() {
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

void move_pacman(int dx, int dy) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;
    
    if (board[new_y][new_x] != '#') {
        if (board[new_y][new_x] == '.') {
            score++;
        }
        board[pacman_y][pacman_x] = '.'; // Leave the current spot
        pacman_x = new_x;
        pacman_y = new_y;
        board[pacman_y][pacman_x] = 'P'; // Move Pac-Man
    }
}

void move_ghost() {
    // Simple random movement for the ghost
    int direction = rand() % 4;
    int new_x = ghost_x;
    int new_y = ghost_y;
    
    if (direction == 0 && board[ghost_y - 1][ghost_x] != '#') new_y--; // Up
    else if (direction == 1 && board[ghost_y + 1][ghost_x] != '#') new_y++; // Down
    else if (direction == 2 && board[ghost_y][ghost_x - 1] != '#') new_x--; // Left
    else if (direction == 3 && board[ghost_y][ghost_x + 1] != '#') new_x++; // Right

    board[ghost_y][ghost_x] = '.'; // Leave the current spot
    ghost_x = new_x;
    ghost_y = new_y;
    board[ghost_y][ghost_x] = 'G'; // Move ghost
}

int main() {
    srand(time(0));
    char input;

    initialize_board();
    
    while (1) {
        draw_board();
        input = get_key_press();
        
        if (input == 'q') break; // Quit the game
        
        switch (input) {
            case 'w': move_pacman(0, -1); break; // Up
            case 's': move_pacman(0, 1); break; // Down
            case 'a': move_pacman(-1, 0); break; // Left
            case 'd': move_pacman(1, 0); break; // Right
        }

        move_ghost(); // Move the ghost
        if (pacman_x == ghost_x && pacman_y == ghost_y) {
            printf("Oh no! You've been caught by the ghost! Game Over.\n");
            break;
        }
        
        usleep(100000); // Delay for a short time
    }

    return 0;
}