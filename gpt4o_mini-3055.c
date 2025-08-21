//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman, ghost;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = '.'; // Food
            }
        }
    }
    pacman.x = 1;
    pacman.y = 1;
    ghost.x = WIDTH - 2;
    ghost.y = HEIGHT - 2;
    grid[pacman.y][pacman.x] = 'P'; // Pac-Man
    grid[ghost.y][ghost.x] = 'G'; // Ghost
}

void draw_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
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

void move_ghost() {
    if (pacman.x < ghost.x) ghost.x--;
    else if (pacman.x > ghost.x) ghost.x++;
    
    if (pacman.y < ghost.y) ghost.y--;
    else if (pacman.y > ghost.y) ghost.y++;
    
    // Prevent ghost from moving through walls
    grid[ghost.y][ghost.x] = 'G';
}

void update_position(char input) {
    grid[pacman.y][pacman.x] = '.'; // Clear current position
    switch (input) {
        case 'w': if (grid[pacman.y - 1][pacman.x] != '#') pacman.y--; break; // Up
        case 's': if (grid[pacman.y + 1][pacman.x] != '#') pacman.y++; break; // Down
        case 'a': if (grid[pacman.y][pacman.x - 1] != '#') pacman.x--; break; // Left
        case 'd': if (grid[pacman.y][pacman.x + 1] != '#') pacman.x++; break; // Right
    }
    if (grid[pacman.y][pacman.x] == '.') {
        grid[pacman.y][pacman.x] = 'P'; // Update pacman position
    }
}

int main() {
    char input;
    int game_running = 1;

    initialize_grid();

    while (game_running) {
        draw_grid();
        
        if (kbhit()) {
            input = getchar();
            if (input == 'q') {
                break; // Quit game
            }
            update_position(input);
        }
        
        move_ghost();
        
        // Check if Ghost caught Pacman
        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            printf("Game Over! Ghost caught you!\n");
            game_running = 0;
        }

        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}