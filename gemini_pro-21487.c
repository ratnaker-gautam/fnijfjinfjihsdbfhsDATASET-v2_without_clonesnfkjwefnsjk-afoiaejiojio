//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player struct
typedef struct {
    int x;
    int y;
    char symbol;
} Player;

// Define the monster struct
typedef struct {
    int x;
    int y;
    char symbol;
    int health;
    int damage;
} Monster;

// Define the game map
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate the game map
void generate_map() {
    // Initialize the map with empty spaces
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }

    // Place the player in the center of the map
    Player player = {MAP_WIDTH / 2, MAP_HEIGHT / 2, '@'};
    map[player.y][player.x] = player.symbol;

    // Generate monsters randomly
    for (int i = 0; i < 10; i++) {
        Monster monster = {rand() % MAP_WIDTH, rand() % MAP_HEIGHT, 'M', 10, 2};
        map[monster.y][monster.x] = monster.symbol;
    }
}

// Function to print the game map
void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Function to handle player input
void handle_input(char input) {
    Player player = {MAP_WIDTH / 2, MAP_HEIGHT / 2, '@'};

    switch (input) {
        case 'w':
            if (map[player.y - 1][player.x] == ' ') {
                map[player.y][player.x] = ' ';
                player.y--;
                map[player.y][player.x] = player.symbol;
            }
            break;
        case 'a':
            if (map[player.y][player.x - 1] == ' ') {
                map[player.y][player.x] = ' ';
                player.x--;
                map[player.y][player.x] = player.symbol;
            }
            break;
        case 's':
            if (map[player.y + 1][player.x] == ' ') {
                map[player.y][player.x] = ' ';
                player.y++;
                map[player.y][player.x] = player.symbol;
            }
            break;
        case 'd':
            if (map[player.y][player.x + 1] == ' ') {
                map[player.y][player.x] = ' ';
                player.x++;
                map[player.y][player.x] = player.symbol;
            }
            break;
        default:
            break;
    }
}

// Main game loop
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate the game map
    generate_map();

    // Print the game map
    print_map();

    // Game loop
    while (1) {
        // Handle player input
        char input = getchar();
        handle_input(input);

        // Print the game map
        print_map();
    }

    return 0;
}