//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER_SYMBOL '@'
#define GOAL_SYMBOL 'G'
#define WALL_SYMBOL '#'
#define EMPTY_SPACE_SYMBOL '.'

// Function to initialize the dungeon with walls and paths
void generate_dungeon(char dungeon[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                dungeon[y][x] = WALL_SYMBOL; // Create walls around the dungeon
            } else {
                dungeon[y][x] = (rand() % 5 == 0) ? WALL_SYMBOL : EMPTY_SPACE_SYMBOL; // Randomly place walls
            }
        }
    }
    // Set a goal somewhere in the dungeon
    dungeon[rand() % (HEIGHT - 2) + 1][rand() % (WIDTH - 2) + 1] = GOAL_SYMBOL;
}

// Function to display the dungeon
void display_dungeon(char dungeon[HEIGHT][WIDTH], int player_x, int player_y) {
    system("clear"); // Clear the terminal before displaying the dungeon
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("%c ", PLAYER_SYMBOL); // Display the player symbol
            } else {
                printf("%c ", dungeon[y][x]); // Display the dungeon symbol
            }
        }
        printf("\n");
    }
}

// Function to move the player
void move_player(char dungeon[HEIGHT][WIDTH], int *player_x, int *player_y, char direction) {
    int new_x = *player_x;
    int new_y = *player_y;

    switch (direction) {
        case 'w': new_y--; break; // Move up
        case 's': new_y++; break; // Move down
        case 'a': new_x--; break; // Move left
        case 'd': new_x++; break; // Move right
    }

    // Check for walls and boundaries
    if (dungeon[new_y][new_x] != WALL_SYMBOL) {
        *player_x = new_x;
        *player_y = new_y;
    }
}

int main() {
    char dungeon[HEIGHT][WIDTH];
    int player_x = 1, player_y = 1; // Starting position of the player
    srand(time(NULL)); // Seed for random number generation

    generate_dungeon(dungeon); // Generate the dungeon

    while (1) {
        display_dungeon(dungeon, player_x, player_y); // Display the dungeon

        // Check if the player has reached the goal
        if (dungeon[player_y][player_x] == GOAL_SYMBOL) {
            printf("You've reached the goal! Congratulations!\n");
            break;
        }

        // Get user input
        printf("Enter your move (w/a/s/d): ");
        char move;
        scanf(" %c", &move);

        // Move the player
        move_player(dungeon, &player_x, &player_y, move);
    }

    return 0;
}