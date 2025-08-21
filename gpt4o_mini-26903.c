//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER 'P'
#define EXIT 'E'

typedef struct {
    int x, y;
} Player;

char dungeon[HEIGHT][WIDTH];

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x] = WALL; // Create walls around the edges
            } else {
                dungeon[y][x] = rand() % 5 == 0 ? WALL : EMPTY; // Randomly place walls
            }
        }
    }

    // Place the exit
    int exit_x, exit_y;
    do {
        exit_x = rand() % (WIDTH - 2) + 1;
        exit_y = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[exit_y][exit_x] != EMPTY);
    dungeon[exit_y][exit_x] = EXIT;

    // Place the player
    int player_x, player_y;
    do {
        player_x = rand() % (WIDTH - 2) + 1;
        player_y = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[player_y][player_x] != EMPTY);
    dungeon[player_y][player_x] = PLAYER;
}

void displayDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

int movePlayer(Player *player, int dx, int dy) {
    int new_x = player->x + dx;
    int new_y = player->y + dy;

    // Check for walls and boundaries
    if (dungeon[new_y][new_x] != WALL) {
        // Check for exit
        if (dungeon[new_y][new_x] == EXIT) {
            return 1; // Player has found the exit
        }

        // Move the player
        dungeon[player->y][player->x] = EMPTY; // Clear old position
        player->x = new_x;
        player->y = new_y;
        dungeon[player->y][player->x] = PLAYER; // Update new position
    }
    return 0; // Player has not found the exit
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    
    Player player;
    player.x = 0; // Initial position will be set later
    player.y = 0; 

    // Find the player's position
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (dungeon[y][x] == PLAYER) {
                player.x = x;
                player.y = y;
            }
        }
    }

    char command;
    int exitFound = 0;

    while (!exitFound) {
        system("clear"); // Clear console
        displayDungeon();
        printf("Enter command (WASD to move, Q to quit): ");
        command = getchar(); 
        getchar(); // Consume newline

        switch (command) {
            case 'w': case 'W':
                exitFound = movePlayer(&player, 0, -1);
                break;
            case 'a': case 'A':
                exitFound = movePlayer(&player, -1, 0);
                break;
            case 's': case 'S':
                exitFound = movePlayer(&player, 0, 1);
                break;
            case 'd': case 'D':
                exitFound = movePlayer(&player, 1, 0);
                break;
            case 'q': case 'Q':
                exitFound = 1; // Exit the game gracefully
                break;
            default:
                printf("Invalid command!\n");
                break;
        }

        if (exitFound) {
            if (dungeon[player.y][player.x] == EXIT) {
                printf("Congratulations! You've found the exit!\n");
            } else {
                printf("Exiting the game...\n");
            }
        }

        usleep(500000); // Sleep for half a second
    }

    return 0;
}