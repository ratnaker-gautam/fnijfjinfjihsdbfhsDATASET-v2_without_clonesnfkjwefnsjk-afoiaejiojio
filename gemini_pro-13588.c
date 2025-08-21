//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
int player_x, player_y; // Player position
int map_width, map_height; // Map dimensions
char map[75][75]; // Map data
int enemies_count; // Number of enemies on the map
int enemies_positions[75][75]; // Enemies positions

// Function to initialize the game
void init_game()
{
    // Set map dimensions
    map_width = 75;
    map_height = 75;

    // Clear the map
    memset(map, ' ', sizeof(map));

    // Place the player in the center of the map
    player_x = map_width / 2;
    player_y = map_height / 2;

    // Generate enemies
    enemies_count = 10;
    for (int i = 0; i < enemies_count; i++) {
        int x, y;
        // Generate random position for each enemy
        do {
          x = rand() % map_width;
          y = rand() % map_height;
        } while (x == player_x && y == player_y);
        
        enemies_positions[i][0] = x;
        enemies_positions[i][1] = y;
    }
}

// Function to draw the game map
void draw_map()
{
    // Clear the screen
    system("clear");

    // Draw the map
    for (int i = 0; i < map_height; i++) {
        for (int j = 0; j < map_width; j++) {
            if (i == player_y && j == player_x) {
                printf("@"); // Player symbol
            } else if (is_enemy(j, i)) {
                printf("E"); // Enemy symbol
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to check if there is an enemy at the given position
int is_enemy(int x, int y) {
  for (int i = 0; i < enemies_count; i++) {
    if (enemies_positions[i][0] == x && enemies_positions[i][1] == y) {
      return 1;
    }  
  }
  return 0;
}

// Function to move the player
void move_player(int dx, int dy)
{
    // Check if the move is valid
    if (player_x + dx >= 0 && player_x + dx < map_width && player_y + dy >= 0 && player_y + dy < map_height) {
        // Move the player
        player_x += dx;
        player_y += dy;
    }
}

// Function to update the game logic
void update_game()
{
    // Move the enemies
    for (int i = 0; i < enemies_count; i++) {
        int dx, dy;
        // Generate random direction for each enemy
        do {
          dx = rand() % 3 - 1;
          dy = rand() % 3 - 1;
        } while (dx == 0 && dy == 0);
        
        // Move the enemy
        enemies_positions[i][0] += dx;
        enemies_positions[i][1] += dy;
    }
}

// Function to check if the player has won or lost
int check_game_over() {
  // Check if the player has reached the exit
  if (player_x == map_width - 1 && player_y == map_height - 1) {
    return 1; // Player has won
  }
  
  // Check if the player has been killed by an enemy
  for (int i = 0; i < enemies_count; i++) {
    if (enemies_positions[i][0] == player_x && enemies_positions[i][1] == player_y) {
      return -1; // Player has lost
    }  
  }
  
  return 0; // Game is still ongoing
}

// Function to get player input
int get_input()
{
    int ch;

    // Get a character from the user
    ch = getchar();

    // Return the character
    return ch;
}

// Main game loop
int main()
{
    // Initialize the game
    init_game();

    // Game loop
    while (1) {
        // Draw the map
        draw_map();

        // Get player input
        int ch = get_input();

        // Move the player
        switch (ch) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'q':
                return 0; // Quit the game
        }

        // Update the game logic
        update_game();

        // Check if the game is over
        int game_over = check_game_over();
        if (game_over == 1) {
            // Player has won
            printf("You win!\n");
            return 0;
        } else if (game_over == -1) {
            // Player has lost
            printf("You lose!\n");
            return 0;
        }
    }

    return 0;
}