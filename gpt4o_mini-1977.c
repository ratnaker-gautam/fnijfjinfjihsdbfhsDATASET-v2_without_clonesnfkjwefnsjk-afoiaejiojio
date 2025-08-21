//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

Player player;
Enemy enemies[NUM_ENEMIES];
char gameMap[HEIGHT][WIDTH];

// Function prototypes
void initializeGame();
void drawMap();
void movePlayer(char direction);
void spawnEnemies();
void updateEnemies();
void checkGameOver();

int main() {
    char input;
    
    initializeGame();
    
    while (1) {
        system("clear"); // Clear the console
        drawMap();
        checkGameOver();
        printf("Move (WASD) or Quit (Q): ");
        input = getchar();
        while (getchar() != '\n'); // Clear the input buffer
        
        if (input == 'Q' || input == 'q') {
            break;
        }
        movePlayer(input);
        updateEnemies();
    }
    
    printf("Game Over!\n");
    return 0;
}

void initializeGame() {
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    spawnEnemies();
    
    // Initialize the game map
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            gameMap[i][j] = '.';
        }
    }
}

void drawMap() {
    gameMap[player.y][player.x] = '@'; // Player symbol
    for (int i = 0; i < NUM_ENEMIES; i++) {
        gameMap[enemies[i].y][enemies[i].x] = 'E'; // Enemy symbol
    }
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", gameMap[i][j]);
        }
        printf("\n");
    }
    
    // Reset player position on the map for next draw
    gameMap[player.y][player.x] = '.';
}

void movePlayer(char direction) {
    switch (direction) {
        case 'w': // Move up
            if (player.y > 0) player.y--;
            break;
        case 's': // Move down
            if (player.y < HEIGHT - 1) player.y++;
            break;
        case 'a': // Move left
            if (player.x > 0) player.x--;
            break;
        case 'd': // Move right
            if (player.x < WIDTH - 1) player.x++;
            break;
    }
}

void spawnEnemies() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
    }
}

void updateEnemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].x < player.x) enemies[i].x++;
        if (enemies[i].x > player.x) enemies[i].x--;
        if (enemies[i].y < player.y) enemies[i].y++;
        if (enemies[i].y > player.y) enemies[i].y--;
    }
}

void checkGameOver() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].x == player.x && enemies[i].y == player.y) {
            printf("An enemy got you! You were too paranoid...\n");
            exit(0);
        }
    }
}