//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3

typedef struct {
    int x, y;
} Entity;

char grid[HEIGHT][WIDTH];
Entity player, ghosts[GHOSTS];
int score = 0, gameOver = 0;

// Function to hide the cursor
void hideCursor() {
    printf("\e[?25l");
}

// Function to show the cursor
void showCursor() {
    printf("\e[?25h");
}

// Function to initialize the game
void initGame() {
    // Initialize grid and player
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    player.x = 1;
    player.y = 1;

    // Place walls
    for (int i = 0; i < WIDTH; i++) {
        grid[0][i] = '#'; // Top wall
        grid[HEIGHT - 1][i] = '#'; // Bottom wall
    }
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0] = '#'; // Left wall
        grid[i][WIDTH - 1] = '#'; // Right wall
    }
    
    // Initialize ghosts randomly
    srand(time(NULL));
    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[i].y][ghosts[i].x] = 'G';
    }

    // Place food
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (grid[i][j] == ' ') {
                grid[i][j] = '.';
            }
        }
    }
}

// Function to render the game
void render() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("P");
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

// Function to read input without waiting for Enter key
int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    
    int character = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if(character != EOF) {
        ungetc(character, stdin);
        return 1;
    }
    return 0;
}

// Function to move ghosts randomly
void moveGhosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int direction = rand() % 4;
        int newX = ghosts[i].x;
        int newY = ghosts[i].y;

        if (direction == 0) newY--; // Up
        else if (direction == 1) newY++; // Down
        else if (direction == 2) newX--; // Left
        else if (direction == 3) newX++; // Right

        if (newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
            grid[ghosts[i].y][ghosts[i].x] = ' ';
            ghosts[i].x = newX;
            ghosts[i].y = newY;
            grid[ghosts[i].y][ghosts[i].x] = 'G';
        }
    }
}

// Function to check for collisions
void checkCollision() {
    for (int i = 0; i < GHOSTS; i++) {
        if (player.x == ghosts[i].x && player.y == ghosts[i].y) {
            gameOver = 1;
        }
    }
}

// Function to update player position
void updatePlayer(char input) {
    int newX = player.x;
    int newY = player.y;

    if (input == 'w') newY--; // Up
    else if (input == 's') newY++; // Down
    else if (input == 'a') newX--; // Left
    else if (input == 'd') newX++; // Right

    if (grid[newY][newX] != '#' && newX > 0 && newX < WIDTH - 1 && newY > 0 && newY < HEIGHT - 1) {
        player.x = newX;
        player.y = newY;

        if (grid[newY][newX] == '.') {
            score++;
            grid[newY][newX] = ' ';
        }
    }
}

int main() {
    hideCursor();
    initGame();

    while (!gameOver) {
        render();
        if (kbhit()) {
            char input = getchar();
            updatePlayer(input);
        }
        moveGhosts();
        checkCollision();
        usleep(100000); // Control game speed
    }
    
    showCursor();
    printf("Game Over! Your score: %d\n", score);
    return 0;
}