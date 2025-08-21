//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROCKS 10
#define MAP_SIZE 20

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int active;
} Rock;

void initialize(Rock rocks[MAX_ROCKS], Player *player);
void draw_map(Rock rocks[MAX_ROCKS], Player player);
void place_rocks(Rock rocks[MAX_ROCKS]);
int update_rocks(Rock rocks[MAX_ROCKS]);
int check_collision(Player player, Rock rocks[MAX_ROCKS]);
void move_player(Player *player, char direction);

int main() {
    Player player;
    Rock rocks[MAX_ROCKS];
    char command;
    int points = 0;

    srand(time(NULL));
    initialize(rocks, &player);

    while (1) {
        system("clear");  // Clear terminal for new frame
        draw_map(rocks, player);

        printf("Points: %d\n", points);
        printf("Move your character (W/A/S/D to move, Q to quit): ");
        scanf(" %c", &command);

        if (command == 'Q' || command == 'q') {
            break;
        }
        
        move_player(&player, command);
        points += update_rocks(rocks);
        
        if (check_collision(player, rocks)) {
            printf("Game Over! You hit a rock!\n");
            break;
        }
    }
    
    printf("Final Points: %d\n", points);
    return 0;
}

void initialize(Rock rocks[MAX_ROCKS], Player *player) {
    player->x = MAP_SIZE / 2;
    player->y = MAP_SIZE / 2;
    place_rocks(rocks);
}

void draw_map(Rock rocks[MAX_ROCKS], Player player) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == player.x && y == player.y) {
                printf("P ");  // Player representation
            } else {
                int found = 0;
                for (int i = 0; i < MAX_ROCKS; i++) {
                    if (rocks[i].active && rocks[i].x == x && rocks[i].y == y) {
                        printf("R ");  // Rock representation
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf(". ");  // Empty space representation
                }
            }
        }
        printf("\n");
    }
}

void place_rocks(Rock rocks[MAX_ROCKS]) {
    for (int i = 0; i < MAX_ROCKS; i++) {
        rocks[i].active = 1; // Make all rocks active initially
        rocks[i].x = rand() % MAP_SIZE;
        rocks[i].y = rand() % MAP_SIZE;

        while (rocks[i].x == MAP_SIZE / 2 && rocks[i].y == MAP_SIZE / 2) {
            rocks[i].x = rand() % MAP_SIZE; // Regenerate rocks if they spawn at player location
            rocks[i].y = rand() % MAP_SIZE;  
        }
    }
}

int update_rocks(Rock rocks[MAX_ROCKS]) {
    int points = 0;
    for (int i = 0; i < MAX_ROCKS; i++) {
        if (rocks[i].active) {
            if (rocks[i].y < MAP_SIZE - 1) {
                rocks[i].y++;  // Move rock downwards
            } else {
                rocks[i].active = 0; // Deactivate rock after it moves off the map
                points++;
            }
        }
    }
    return points;
}

int check_collision(Player player, Rock rocks[MAX_ROCKS]) {
    for (int i = 0; i < MAX_ROCKS; i++) {
        if (rocks[i].active && rocks[i].x == player.x && rocks[i].y == player.y) {
            return 1;  // Collision detected
        }
    }
    return 0;  // No collision
}

void move_player(Player *player, char direction) {
    switch (direction) {
        case 'W':
        case 'w':
            if (player->y > 0) player->y--; // Move up
            break;
        case 'A':
        case 'a':
            if (player->x > 0) player->x--; // Move left
            break;
        case 'S':
        case 's':
            if (player->y < MAP_SIZE - 1) player->y++; // Move down
            break;
        case 'D':
        case 'd':
            if (player->x < MAP_SIZE - 1) player->x++; // Move right
            break;
        default:
            break; // Invalid input, do nothing
    }
}