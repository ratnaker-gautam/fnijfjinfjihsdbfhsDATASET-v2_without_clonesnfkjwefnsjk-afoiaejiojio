//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define MAP_WIDTH 10
#define MAP_HEIGHT 10
#define PLAYER_SYMBOL '@'
#define GHOST_SYMBOL 'G'
#define WALL_SYMBOL '#'
#define EMPTY_SYMBOL '.'

// Types
typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    char symbol;
} Entity;

// Globals
Entity player;
Entity ghosts[2];
char map[MAP_WIDTH][MAP_HEIGHT];

// Functions
void init_map();
void draw_map();
void move_player(int dx, int dy);
void move_ghosts();
int check_collision(Entity *e1, Entity *e2);
int check_win();
int check_lose();

// Main
int main() {
    // Initialize the game
    init_map();
    draw_map();

    // Game loop
    while (!check_win() && !check_lose()) {
        // Get player input
        int dx, dy;
        printf("Enter move (WASD): ");
        scanf(" %c", &dx);
        switch (dx) {
        case 'w':
            dy = -1;
            break;
        case 'a':
            dx = -1;
            break;
        case 's':
            dy = 1;
            break;
        case 'd':
            dx = 1;
            break;
        default:
            dx = 0;
            dy = 0;
        }

        // Move the player
        move_player(dx, dy);

        // Move the ghosts
        move_ghosts();

        // Check for collisions
        if (check_collision(&player, &ghosts[0]) || check_collision(&player, &ghosts[1])) {
            printf("You lose!\n");
            break;
        }

        // Draw the map
        draw_map();
    }

    // Game over
    if (check_win()) {
        printf("You win!\n");
    } else if (check_lose()) {
        printf("You lose!\n");
    }

    return 0;
}

// Functions
void init_map() {
    // Initialize the map with empty spaces
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[x][y] = EMPTY_SYMBOL;
        }
    }

    // Add walls around the edges of the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        map[0][y] = WALL_SYMBOL;
        map[MAP_WIDTH - 1][y] = WALL_SYMBOL;
    }
    for (int x = 0; x < MAP_WIDTH; x++) {
        map[x][0] = WALL_SYMBOL;
        map[x][MAP_HEIGHT - 1] = WALL_SYMBOL;
    }

    // Place the player in the center of the map
    player.position.x = MAP_WIDTH / 2;
    player.position.y = MAP_HEIGHT / 2;
    player.symbol = PLAYER_SYMBOL;
    map[player.position.x][player.position.y] = player.symbol;

    // Place the ghosts in random locations
    for (int i = 0; i < 2; i++) {
        ghosts[i].position.x = rand() % (MAP_WIDTH - 2) + 1;
        ghosts[i].position.y = rand() % (MAP_HEIGHT - 2) + 1;
        ghosts[i].symbol = GHOST_SYMBOL;
        map[ghosts[i].position.x][ghosts[i].position.y] = ghosts[i].symbol;
    }
}

void draw_map() {
    // Clear the screen
    system("clear");

    // Draw the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    // Check if the move is valid
    if (map[player.position.x + dx][player.position.y + dy] != WALL_SYMBOL) {
        // Move the player
        map[player.position.x][player.position.y] = EMPTY_SYMBOL;
        player.position.x += dx;
        player.position.y += dy;
        map[player.position.x][player.position.y] = player.symbol;
    }
}

void move_ghosts() {
    // Move the ghosts randomly
    for (int i = 0; i < 2; i++) {
        int dx, dy;
        int directions[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
        int direction = rand() % 4;
        dx = directions[direction][0];
        dy = directions[direction][1];

        // Check if the move is valid
        if (map[ghosts[i].position.x + dx][ghosts[i].position.y + dy] != WALL_SYMBOL) {
            // Move the ghost
            map[ghosts[i].position.x][ghosts[i].position.y] = EMPTY_SYMBOL;
            ghosts[i].position.x += dx;
            ghosts[i].position.y += dy;
            map[ghosts[i].position.x][ghosts[i].position.y] = ghosts[i].symbol;
        }
    }
}

int check_collision(Entity *e1, Entity *e2) {
    // Check if the two entities are overlapping
    return e1->position.x == e2->position.x && e1->position.y == e2->position.y;
}

int check_win() {
    // Check if the player has reached the exit
    return player.position.x == MAP_WIDTH - 1 && player.position.y == MAP_HEIGHT - 1;
}

int check_lose() {
    // Check if the player has been caught by a ghost
    return check_collision(&player, &ghosts[0]) || check_collision(&player, &ghosts[1]);
}