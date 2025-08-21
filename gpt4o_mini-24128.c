//GPT-4o-mini DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_SIZE 5
#define TREASURE_COUNT 3
#define TRAP_COUNT 2

typedef struct {
    int x;
    int y;
} Position;

void generate_dungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Position treasures[TREASURE_COUNT], Position traps[TRAP_COUNT]);
void display_dungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Position player);
int move_player(Position *player, char direction);
int check_collision(Position player, Position treasures[TREASURE_COUNT], Position traps[TRAP_COUNT]);
void collect_treasure(Position player, Position treasures[TREASURE_COUNT], int *score);
int is_game_over(Position player, Position traps[TRAP_COUNT]);

int main() {
    char dungeon[DUNGEON_SIZE][DUNGEON_SIZE];
    Position treasures[TREASURE_COUNT];
    Position traps[TRAP_COUNT];
    Position player = {0, 0}; // Starting position
    int score = 0;
    char move;
    
    srand(time(NULL));

    generate_dungeon(dungeon, treasures, traps);

    while (1) {
        display_dungeon(dungeon, player);
        printf("Score: %d\n", score);
        printf("Enter your move (WASD): ");
        scanf(" %c", &move);

        if (move_player(&player, move) == 0) {
            printf("Invalid move!\n");
            continue;
        }

        collect_treasure(player, treasures, &score);
        
        if (is_game_over(player, traps)) {
            display_dungeon(dungeon, player);
            printf("Game Over! Final Score: %d\n", score);
            break;
        }
    }
    
    return 0;
}

void generate_dungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Position treasures[TREASURE_COUNT], Position traps[TRAP_COUNT]) {
    // Initialize dungeon
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            dungeon[i][j] = '.';
        }
    }

    // Place treasures
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while (dungeon[x][y] != '.');
        dungeon[x][y] = 'T';
        treasures[i] = (Position){x, y};
    }

    // Place traps
    for (int i = 0; i < TRAP_COUNT; i++) {
        int x, y;
        do {
            x = rand() % DUNGEON_SIZE;
            y = rand() % DUNGEON_SIZE;
        } while (dungeon[x][y] != '.');
        dungeon[x][y] = 'X';
        traps[i] = (Position){x, y};
    }
}

void display_dungeon(char dungeon[DUNGEON_SIZE][DUNGEON_SIZE], Position player) {
    for (int i = 0; i < DUNGEON_SIZE; i++) {
        for (int j = 0; j < DUNGEON_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("P "); // Player's position
            } else {
                printf("%c ", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int move_player(Position *player, char direction) {
    int new_x = player->x;
    int new_y = player->y;

    switch (direction) {
        case 'w':
        case 'W':
            new_x--;
            break;
        case 'a':
        case 'A':
            new_y--;
            break;
        case 's':
        case 'S':
            new_x++;
            break;
        case 'd':
        case 'D':
            new_y++;
            break;
        default:
            return 0; // Invalid move
    }

    if (new_x >= 0 && new_x < DUNGEON_SIZE && new_y >= 0 && new_y < DUNGEON_SIZE) {
        player->x = new_x;
        player->y = new_y;
        return 1; // Valid move
    }
    
    return 0; // Invalid move
}

void collect_treasure(Position player, Position treasures[TREASURE_COUNT], int *score) {
    for (int i = 0; i < TREASURE_COUNT; i++) {
        if (player.x == treasures[i].x && player.y == treasures[i].y) {
            *score += 10; // Increase score for collecting treasure
            treasures[i].x = -1; // Mark treasure as collected
            treasures[i].y = -1;
        }
    }
}

int is_game_over(Position player, Position traps[TRAP_COUNT]) {
    for (int i = 0; i < TRAP_COUNT; i++) {
        if (player.x == traps[i].x && player.y == traps[i].y) {
            return 1; // Game over
        }
    }
    return 0; // Still playing
}