//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOTS_COUNT 10

typedef struct {
    int x, y;
} Point;

char grid[HEIGHT][WIDTH];
Point player;
Point dots[DOTS_COUNT];
Point enemy;

void setup() {
    // Initialize the grid with walls and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = ' '; // Empty space
            }
        }
    }

    // Place the player in the starting position
    player.x = 1;
    player.y = 1;
    grid[player.y][player.x] = 'P';

    // Place dots randomly in the grid
    for (int i = 0; i < DOTS_COUNT; i++) {
        do {
            dots[i].x = rand() % (WIDTH - 2) + 1;
            dots[i].y = rand() % (HEIGHT - 2) + 1;
        } while (grid[dots[i].y][dots[i].x] != ' '); // Ensure the dot is placed in an empty space
        grid[dots[i].y][dots[i].x] = '.';
    }

    // Place the enemy randomly
    do {
        enemy.x = rand() % (WIDTH - 2) + 1;
        enemy.y = rand() % (HEIGHT - 2) + 1;
    } while (grid[enemy.y][enemy.x] != ' '); // Ensure the enemy is placed in an empty space
    grid[enemy.y][enemy.x] = 'E';
}

void draw() {
    system("clear"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void move_enemy() {
    if (player.x < enemy.x) enemy.x--;
    else if (player.x > enemy.x) enemy.x++;

    if (player.y < enemy.y) enemy.y--;
    else if (player.y > enemy.y) enemy.y++;

    // Check if enemy moves to the player's position
    if (enemy.x == player.x && enemy.y == player.y) {
        printf("Game Over! You were caught by the enemy!\n");
        exit(0);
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void get_input() {
    if (kbhit()) {
        char input = getchar();
        grid[player.y][player.x] = ' '; // Clear current position
        if (input == 'w' && grid[player.y - 1][player.x] != '#') player.y--; // Move up
        else if (input == 's' && grid[player.y + 1][player.x] != '#') player.y++; // Move down
        else if (input == 'a' && grid[player.y][player.x - 1] != '#') player.x--; // Move left
        else if (input == 'd' && grid[player.y][player.x + 1] != '#') player.x++; // Move right

        // Collect dot if present
        if (grid[player.y][player.x] == '.') {
            grid[player.y][player.x] = ' '; // Clear dot
        }
        grid[player.y][player.x] = 'P'; // Update player position
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    setup();

    while (1) {
        draw();
        get_input();
        move_enemy();
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}