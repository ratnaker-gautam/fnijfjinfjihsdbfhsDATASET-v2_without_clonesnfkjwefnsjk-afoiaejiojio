//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_OBSTACLES 5

typedef struct {
    int x;
    int y;
    int score;
} Player;

char grid[HEIGHT][WIDTH];
Player players[2];

void initializeGame();
void displayGrid();
void placeObstacles();
int isCollision(int x, int y);
void movePlayer(int playerIndex, char direction);
void updateScore(int playerIndex);
void playGame();

int main() {
    initializeGame();
    playGame();
    return 0;
}

void initializeGame() {
    srand(time(0));
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = '.';

    // Initialize players
    players[0].x = 0;
    players[0].y = 0;
    players[0].score = 0;

    players[1].x = WIDTH - 1;
    players[1].y = HEIGHT - 1;
    players[1].score = 0;

    placeObstacles();
}

void placeObstacles() {
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (grid[y][x] != '.'); // Ensure obstacle doesn't overwrite player positions
        grid[y][x] = '#';
    }
}

void displayGrid() {
    system("clear");
    printf("Scores: Player 1: %d | Player 2: %d\n", players[0].score, players[1].score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (players[0].x == j && players[0].y == i)
                printf("1 ");
            else if (players[1].x == j && players[1].y == i)
                printf("2 ");
            else
                printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

int isCollision(int x, int y) {
    return (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || grid[y][x] == '#');
}

void movePlayer(int playerIndex, char direction) {
    int newX = players[playerIndex].x;
    int newY = players[playerIndex].y;

    switch (direction) {
        case 'w': newY--; break;  // Move up
        case 's': newY++; break;  // Move down
        case 'a': newX--; break;  // Move left
        case 'd': newX++; break;  // Move right
        default: printf("Invalid move!\n"); return;
    }

    if (!isCollision(newX, newY)) {
        players[playerIndex].x = newX;
        players[playerIndex].y = newY;
        updateScore(playerIndex);
    } else {
        printf("Collision detected! You can't move there.\n");
    }
}

void updateScore(int playerIndex) {
    players[playerIndex].score += 1;  // Award points for moving to a new spot
}

void playGame() {
    char input;
    while (1) {
        displayGrid();
        printf("Player 1, enter move (w/a/s/d) or 'q' to quit: ");
        scanf(" %c", &input);
        if (input == 'q') break;
        movePlayer(0, input);

        displayGrid();
        printf("Player 2, enter move (w/a/s/d) or 'q' to quit: ");
        scanf(" %c", &input);
        if (input == 'q') break;
        movePlayer(1, input);
    }
    printf("Game Over! Final Scores: Player 1: %d | Player 2: %d\n", players[0].score, players[1].score);
}