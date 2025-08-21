//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

char grid[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghosts[MAX_GHOSTS][2];
int ghost_count = 3;

struct termios original, new;

void setup_grid() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = '.'; // Dot
            }
        }
    }
    // Place Pac-Man
    pacman_x = 1;
    pacman_y = 1;
    grid[pacman_y][pacman_x] = 'P';
    // Place Ghosts
    for(int i = 0; i < ghost_count; i++) {
        ghosts[i][0] = rand() % (HEIGHT - 2) + 1; // Random y
        ghosts[i][1] = rand() % (WIDTH - 2) + 1; // Random x
        grid[ghosts[i][0]][ghosts[i][1]] = 'G';
    }
}

void draw_grid() {
    system("clear");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int kbhit() {
    int ch = 0;    
    tcgetattr(STDIN_FILENO, &original);
    new = original;
    new.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new);
    fcntl(STDIN_FILENO, F_SETFL, O_NONBLOCK);
    
    ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSANOW, &original);
    fcntl(STDIN_FILENO, F_SETFL, 0);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    grid[pacman_y][pacman_x] = '.'; // Clear current position
    if(direction == 'w' && pacman_y > 1) pacman_y--;
    if(direction == 's' && pacman_y < HEIGHT - 2) pacman_y++;
    if(direction == 'a' && pacman_x > 1) pacman_x--;
    if(direction == 'd' && pacman_x < WIDTH - 2) pacman_x++;
    // Collect dot
    if(grid[pacman_y][pacman_x] == '.') {
        grid[pacman_y][pacman_x] = 'P';
    }
}

void move_ghosts() {
    for(int i = 0; i < ghost_count; i++) {
        int dir = rand() % 4; // Random movement
        int new_y = ghosts[i][0];
        int new_x = ghosts[i][1];
        if(dir == 0 && new_y > 1) new_y--; // Move up
        else if(dir == 1 && new_y < HEIGHT - 2) new_y++; // Move down
        else if(dir == 2 && new_x > 1) new_x--; // Move left
        else if(dir == 3 && new_x < WIDTH - 2) new_x++; // Move right
        
        // Check for collision with Pac-Man
        if(new_x == pacman_x && new_y == pacman_y) {
            printf("Game Over! You've been caught by a ghost.\n");
            exit(0);
        }
        
        grid[ghosts[i][0]][ghosts[i][1]] = '.'; // Clear old position
        ghosts[i][0] = new_y; 
        ghosts[i][1] = new_x;
        grid[new_y][new_x] = 'G'; // Place ghost in new position
    }
}

int main() {
    srand(time(NULL));
    setup_grid();
    
    while(1) {
        draw_grid();
        if(kbhit()) {
            char direction = getchar();
            if(direction == 'q') break; // Quit game
            move_pacman(direction);
        }
        move_ghosts();
        usleep(200000); // Control game speed
    }
    
    return 0;
}