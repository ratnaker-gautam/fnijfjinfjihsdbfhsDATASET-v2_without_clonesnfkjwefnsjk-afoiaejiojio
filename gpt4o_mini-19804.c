//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ENEMIES 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

char grid[HEIGHT][WIDTH];
Player player;
Enemy enemies[NUM_ENEMIES];
int score = 0;
int game_running = 1;

// Function prototypes
void initializeGame();
void draw();
void input();
void logic();
int kbhit();
char getch();
void move_enemies();

int main() {
    initializeGame();
    
    while (game_running) {
        draw();
        input();
        logic();
        usleep(200000); // Sleep for 200 milliseconds
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}

void initializeGame() {
    // Clear and initialize the grid
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = ' ';
    
    // Set up walls
    for (int i = 0; i < WIDTH; i++) {
        grid[0][i] = '#';
        grid[HEIGHT - 1][i] = '#';
    }
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0] = '#';
        grid[i][WIDTH - 1] = '#';
    }

    player.x = 1;
    player.y = 1;
    grid[player.y][player.x] = 'C';  // Representing Player as 'C' for Cyber
    score = 0;

    // Initialize enemy positions
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % (WIDTH - 2) + 1; // Random position
        enemies[i].y = rand() % (HEIGHT - 2) + 1; // Random position
        grid[enemies[i].y][enemies[i].x] = 'E';  // Representing Enemy as 'E'
    }
}

void draw() {
    system("clear"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void input() {
    if (kbhit()) {
        char current = getch();
        switch (current) {
            case 'w': if (grid[player.y - 1][player.x] != '#') player.y--; break; // Move up
            case 's': if (grid[player.y + 1][player.x] != '#') player.y++; break; // Move down
            case 'a': if (grid[player.y][player.x - 1] != '#') player.x--; break; // Move left
            case 'd': if (grid[player.y][player.x + 1] != '#') player.x++; break; // Move right
            case 'q': game_running = 0; break; // Quit the game
        }
    }
}

void logic() {
    // Collision detection with enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (player.x == enemies[i].x && player.y == enemies[i].y) {
            game_running = 0; // End the game if player collides with an enemy
        }
    }

    // Clear player previous position
    grid[player.y][player.x] = ' ';
    
    // Update player position in grid
    grid[player.y][player.x] = 'C'; // Update Player position
    score++; // Increase score over time
    move_enemies(); // Move enemies
}

void move_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        int direction = rand() % 4;
        switch (direction) {
            case 0: if (grid[enemies[i].y - 1][enemies[i].x] != '#') enemies[i].y--; break; // Move up
            case 1: if (grid[enemies[i].y + 1][enemies[i].x] != '#') enemies[i].y++; break; // Move down
            case 2: if (grid[enemies[i].y][enemies[i].x - 1] != '#') enemies[i].x--; break; // Move left
            case 3: if (grid[enemies[i].y][enemies[i].x + 1] != '#') enemies[i].x++; break; // Move right
        }
        // Update enemy position in grid
        grid[enemies[i].y][enemies[i].x] = 'E';
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if (c != EOF) {
        ungetc(c, stdin);
        return 1; // True
    }
    return 0; // False
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror ("tcsetattr()");
    old.c_lflag &= ~ICANON; // Set raw mode
    old.c_lflag &= ~ECHO; // Don't echo input
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0) perror ("read()");
    old.c_lflag |= ICANON; // Restore terminal settings
    tcsetattr(0, TCSADRAIN, &old);
    return (buf);
}