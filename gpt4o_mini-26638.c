//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define ENEMY_VISION 2

typedef struct {
    int x, y;
} Position;

void initialize_game(int game_board[SIZE][SIZE], Position *player, Position *enemy);
void display_board(int game_board[SIZE][SIZE], Position player, Position enemy);
int is_within_enemy_vision(Position player, Position enemy);
void move_player(Position *player);
void move_enemy(Position *enemy, Position player);
int has_won(int collected_items);

int main() {
    int game_board[SIZE][SIZE] = {0};
    Position player, enemy;
    int collected_items = 0;

    srand(time(NULL));
    initialize_game(game_board, &player, &enemy);

    while (1) {
        display_board(game_board, player, enemy);
        
        if (is_within_enemy_vision(player, enemy)) {
            printf("You've been spotted! Game Over.\n");
            break;
        }

        printf("Items collected: %d\n", collected_items);
        
        move_player(&player);
        collected_items += game_board[player.x][player.y]++;
        
        if (has_won(collected_items)) {
            printf("Congratulations! You've collected all items!\n");
            break;
        }

        move_enemy(&enemy, player);
    }
    
    return 0;
}

void initialize_game(int game_board[SIZE][SIZE], Position *player, Position *enemy) {
    player->x = rand() % SIZE;
    player->y = rand() % SIZE;
    game_board[player->x][player->y]++; // Increment item count at player's start position

    enemy->x = rand() % SIZE;
    enemy->y = rand() % SIZE;

    // Ensure enemy starts at a different location than player
    while (enemy->x == player->x && enemy->y == player->y) {
        enemy->x = rand() % SIZE;
        enemy->y = rand() % SIZE;
    }

    // Randomly place items on the board
    for (int i = 0; i < 5; i++) { // 5 items total
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (!(x == player->x && y == player->y) && !(x == enemy->x && y == enemy->y)) {
            game_board[x][y]++;
        } 
    }
}

void display_board(int game_board[SIZE][SIZE], Position player, Position enemy) {
    system("clear");
    printf("Game Board:\n");

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf(" P ");
            } else if (i == enemy.x && j == enemy.y) {
                printf(" E ");
            } else {
                printf(" %d ", game_board[i][j]);
            }
        }
        printf("\n");
    }
}

int is_within_enemy_vision(Position player, Position enemy) {
    return (abs(player.x - enemy.x) <= ENEMY_VISION) && 
           (abs(player.y - enemy.y) <= ENEMY_VISION);
}

void move_player(Position *player) {
    char direction;
    printf("Move (WASD): ");
    scanf(" %c", &direction);

    int new_x = player->x;
    int new_y = player->y;

    // Update position based on input
    switch (direction) {
        case 'w': new_x--; break;
        case 'a': new_y--; break;
        case 's': new_x++; break;
        case 'd': new_y++; break;
        default: printf("Invalid input! Try again.\n"); return;
    }

    // Check bounds
    if (new_x >= 0 && new_x < SIZE && new_y >= 0 && new_y < SIZE) {
        player->x = new_x;
        player->y = new_y;
    } else {
        printf("Can't move outside the board! Stay paranoid!\n");
    }
}

void move_enemy(Position *enemy, Position player) {
    if (enemy->x < player.x) enemy->x++;
    else if (enemy->x > player.x) enemy->x--;

    if (enemy->y < player.y) enemy->y++;
    else if (enemy->y > player.y) enemy->y--;
}

int has_won(int collected_items) {
    return collected_items >= 5; // Player wins after collecting 5 items
}