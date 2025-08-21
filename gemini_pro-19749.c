//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;
int enemy_x, enemy_y;
int score;

void init_game() {
    // Initialize the map with empty spaces
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = ' ';
        }
    }

    // Place the player in the center of the map
    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;

    // Place the enemy randomly on the map
    enemy_x = rand() % MAP_WIDTH;
    enemy_y = rand() % MAP_HEIGHT;

    // Initialize the score to 0
    score = 0;
}

void draw_map() {
    // Clear the screen
    system("clear");

    // Draw the top border of the map
    printf("+");
    for (int i = 0; i < MAP_WIDTH; i++) {
        printf("-");
    }
    printf("+");
    printf("\n");

    // Draw the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("@");
            } else if (i == enemy_y && j == enemy_x) {
                printf("E");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("|");
        printf("\n");
    }

    // Draw the bottom border of the map
    printf("+");
    for (int i = 0; i < MAP_WIDTH; i++) {
        printf("-");
    }
    printf("+");
    printf("\n");

    // Display the score
    printf("Score: %d\n", score);
}

void move_player(int dx, int dy) {
    // Check if the player is trying to move out of the map
    if (player_x + dx < 0 || player_x + dx >= MAP_WIDTH || player_y + dy < 0 || player_y + dy >= MAP_HEIGHT) {
        return;
    }

    // Check if the player is trying to move into the enemy
    if (player_x + dx == enemy_x && player_y + dy == enemy_y) {
        return;
    }

    // Move the player
    player_x += dx;
    player_y += dy;
}

void move_enemy() {
    // Get the difference between the player's and enemy's positions
    int dx = player_x - enemy_x;
    int dy = player_y - enemy_y;

    // Move the enemy towards the player
    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            enemy_x++;
        } else {
            enemy_x--;
        }
    } else {
        if (dy > 0) {
            enemy_y++;
        } else {
            enemy_y--;
        }
    }

    // Check if the enemy has caught the player
    if (enemy_x == player_x && enemy_y == player_y) {
        // Game over!
        printf("Game over!\n");
        exit(0);
    }
}

void handle_input() {
    // Get the player's input
    char input = getchar();

    // Handle the input
    switch (input) {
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
            // Quit the game
            exit(0);
            break;
    }
}

int main() {
    // Initialize the game
    init_game();

    // Main game loop
    while (1) {
        // Draw the map
        draw_map();

        // Handle player input
        handle_input();

        // Move the enemy
        move_enemy();

        // Check if the player has collected all the coins
        if (score == MAP_WIDTH * MAP_HEIGHT) {
            // You win!
            printf("You win!\n");
            exit(0);
        }
    }

    return 0;
}