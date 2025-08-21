//GPT-4o-mini DATASET v1.0 Category: Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_TURNS 10
#define BOARD_SIZE 10
#define EMPTY '.'
#define PLAYER 'P'
#define ENEMY 'E'
#define TARGET 'T'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Enemy;

typedef struct {
    Position pos;
} Player;

void initBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            board[i][j] = EMPTY;
}

void placePlayer(Player *player, char board[BOARD_SIZE][BOARD_SIZE]) {
    player->pos.x = rand() % BOARD_SIZE;
    player->pos.y = rand() % BOARD_SIZE;
    board[player->pos.x][player->pos.y] = PLAYER;
}

void placeEnemy(Enemy *enemy, char board[BOARD_SIZE][BOARD_SIZE]) {
    do {
        enemy->pos.x = rand() % BOARD_SIZE;
        enemy->pos.y = rand() % BOARD_SIZE;
    } while (board[enemy->pos.x][enemy->pos.y] != EMPTY);
    enemy->alive = 1;
    board[enemy->pos.x][enemy->pos.y] = ENEMY;
}

void placeTarget(char board[BOARD_SIZE][BOARD_SIZE]) {
    int target_x, target_y;
    do {
        target_x = rand() % BOARD_SIZE;
        target_y = rand() % BOARD_SIZE;
    } while (board[target_x][target_y] != EMPTY);
    board[target_x][target_y] = TARGET;
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int checkGameOver(Enemy enemies[MAX_ENEMIES], Player player) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].pos.x == player.pos.x && enemies[i].pos.y == player.pos.y) {
            return 1; // Game over, player is caught
        }
    }
    return 0; // Game continues
}

void moveEnemies(Enemy enemies[MAX_ENEMIES], char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            int direction = rand() % 4; // Random direction
            int new_x = enemies[i].pos.x;
            int new_y = enemies[i].pos.y;

            switch (direction) {
                case 0: new_x--; break; // Move up
                case 1: new_x++; break; // Move down
                case 2: new_y--; break; // Move left
                case 3: new_y++; break; // Move right
            }

            // Bound check
            if (new_x >= 0 && new_x < BOARD_SIZE && new_y >= 0 && new_y < BOARD_SIZE && board[new_x][new_y] == EMPTY) {
                board[enemies[i].pos.x][enemies[i].pos.y] = EMPTY; // Clear old position
                enemies[i].pos.x = new_x;
                enemies[i].pos.y = new_y;
                board[new_x][new_y] = ENEMY; // Set new position
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    Player player;
    Enemy enemies[MAX_ENEMIES];
    char board[BOARD_SIZE][BOARD_SIZE];
    
    initBoard(board);
    placePlayer(&player, board);
    for (int i = 0; i < MAX_ENEMIES; i++) {
        placeEnemy(&enemies[i], board);
    }
    placeTarget(board);

    printf("Welcome to the 'Escape from the Enemies' game!\n");
    
    int turns = 0;
    while (turns < MAX_TURNS) {
        displayBoard(board);
        printf("Turn %d - Move your character (WASD): ", turns + 1);
        
        char move;
        scanf(" %c", &move);
        
        board[player.pos.x][player.pos.y] = EMPTY; // Clear old position
        
        switch (move) {
            case 'w': if (player.pos.x > 0) player.pos.x--; break; // Up
            case 's': if (player.pos.x < BOARD_SIZE - 1) player.pos.x++; break; // Down
            case 'a': if (player.pos.y > 0) player.pos.y--; break; // Left
            case 'd': if (player.pos.y < BOARD_SIZE - 1) player.pos.y++; break; // Right
            default: printf("Invalid Move! Use WASD.\n"); continue;
        }
        
        board[player.pos.x][player.pos.y] = PLAYER; // Set new position
        moveEnemies(enemies, board);
        
        if (checkGameOver(enemies, player)) {
            printf("Game Over! You have been caught by an enemy!\n");
            break;
        }

        // Check if player has reached the target (not implemented, placeholder)
        // if (player.hasReachedTarget) {
        //     printf("Congratulations! You've reached the target!\n");
        //     break;
        // }

        turns++;
    }

    printf("Thank you for playing! Exiting the game...\n");
    return 0;
}