//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

// The map is represented as a 2D array of characters, where each character represents a different type of terrain.
char map[N][N];

// The player is represented by a struct that contains their position and heading.
struct player {
    int x;
    int y;
    int heading;
};

// The goal is represented by a struct that contains its position.
struct goal {
    int x;
    int y;
};

// Function to generate a random map.
void generate_map() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            map[i][j] = rand() % 4;  // 0 = open, 1 = forest, 2 = mountain, 3 = water
        }
    }
}

// Function to print the map to the console.
void print_map() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            switch (map[i][j]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("F");
                    break;
                case 2:
                    printf("M");
                    break;
                case 3:
                    printf("W");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to move the player in the specified direction.
void move_player(struct player *player, int direction) {
    switch (direction) {
        case 0:  // North
            player->y--;
            break;
        case 1:  // East
            player->x++;
            break;
        case 2:  // South
            player->y++;
            break;
        case 3:  // West
            player->x--;
            break;
    }
}

// Function to check if the player has reached the goal.
int check_goal(struct player *player, struct goal *goal) {
    return player->x == goal->x && player->y == goal->y;
}

// Function to play the game.
void play_game() {
    // Generate a random map.
    generate_map();

    // Create the player and goal.
    struct player player = {0, 0, 0};
    struct goal goal = {N - 1, N - 1};

    // Print the initial map.
    print_map();

    // Main game loop.
    while (!check_goal(&player, &goal)) {
        // Get the player's input.
        int direction;
        printf("Enter a direction (0 = North, 1 = East, 2 = South, 3 = West): ");
        scanf("%d", &direction);

        // Move the player.
        move_player(&player, direction);

        // Print the updated map.
        print_map();
    }

    // The player has reached the goal!
    printf("Congratulations! You have reached the goal.\n");
}

int main() {
    // Seed the random number generator.
    srand(time(NULL));

    // Play the game.
    play_game();

    return 0;
}