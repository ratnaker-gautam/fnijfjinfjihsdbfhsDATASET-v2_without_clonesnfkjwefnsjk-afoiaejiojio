//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER 'P'
#define WALL '#'
#define FOOD '.'
#define EMPTY ' '
#define GHOST 'G'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Ghost;

char grid[HEIGHT][WIDTH];
Player player;
Ghost ghost;
int food_count = 0, score = 0;

void setup() {
    // Initialize the grid with walls, foods and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL; // Create walls
            } else if (i % 2 == 0 && j % 2 == 0) {
                grid[i][j] = FOOD; // Place food
                food_count++;
            } else {
                grid[i][j] = EMPTY; // Empty spaces
            }
        }
    }
    
    // Place Player
    player.x = 1;
    player.y = 1;
    grid[player.y][player.x] = PLAYER;

    // Place Ghost
    ghost.x = WIDTH - 2;
    ghost.y = HEIGHT - 2;
    grid[ghost.y][ghost.x] = GHOST;
}

void printGrid() {
    system("clear"); // Clear terminal for better visibility
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d   Food left: %d\n", score, food_count);
}

int getch() {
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

void moveGhost() {
    // Simple ghost movement logic
    if (ghost.x > player.x) ghost.x--;
    else if (ghost.x < player.x) ghost.x++;
    
    if (ghost.y > player.y) ghost.y--;
    else if (ghost.y < player.y) ghost.y++;

    if (grid[ghost.y][ghost.x] == PLAYER) {
        printf("Game Over! You were caught by the ghost!\n");
        exit(0);
    }
}

void movePlayer(int direction) {
    int new_x = player.x, new_y = player.y;

    if (direction == 'w') new_y--; // Move up
    else if (direction == 's') new_y++; // Move down
    else if (direction == 'a') new_x--; // Move left
    else if (direction == 'd') new_x++; // Move right

    if (grid[new_y][new_x] != WALL) {
        if (grid[new_y][new_x] == FOOD) {
            score++;
            food_count--;
        }
        grid[player.y][player.x] = EMPTY; // Clear old position
        player.x = new_x;
        player.y = new_y;
        grid[player.y][player.x] = PLAYER; // Update new position
    }
}

int main() {
    setup();
    while (food_count > 0) {
        printGrid();
        moveGhost();

        int direction = getch(); // Get player input
        movePlayer(direction);

        usleep(200000); // Delay for a smoother movement
    }
    printf("Congratulations! You've eaten all the food!\n");
    return 0;
}