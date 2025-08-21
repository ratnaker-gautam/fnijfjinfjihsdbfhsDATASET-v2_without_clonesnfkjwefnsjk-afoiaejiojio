//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define TREASURE 'T'
#define OPEN '.'
#define WALL '#'
#define PLAYER 'P'

typedef struct {
    int x, y;
} Player;

char dungeon[HEIGHT][WIDTH];

void initialize_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                dungeon[i][j] = WALL;
            } else {
                dungeon[i][j] = rand() % 5 < 1 ? WALL : OPEN; // 20% wall chance
            }
        }
    }
    // Place treasure in a random open space
    int treasure_x, treasure_y;
    do {
        treasure_x = rand() % (WIDTH - 2) + 1;
        treasure_y = rand() % (HEIGHT - 2) + 1;
    } while(dungeon[treasure_y][treasure_x] != OPEN);
    dungeon[treasure_y][treasure_x] = TREASURE;
}

void place_player(Player *player) {
    do {
        player->x = rand() % (WIDTH - 2) + 1;
        player->y = rand() % (HEIGHT - 2) + 1;
    } while(dungeon[player->y][player->x] != OPEN);
    dungeon[player->y][player->x] = PLAYER;
}

void print_dungeon(Player *player) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player->y && j == player->x) {
                printf("%c", PLAYER);
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(Player *player, char direction) {
    int new_x = player->x;
    int new_y = player->y;
    
    if (direction == 'w') new_y--;
    else if (direction == 's') new_y++;
    else if (direction == 'a') new_x--;
    else if (direction == 'd') new_x++;

    if (dungeon[new_y][new_x] != WALL) {
        dungeon[player->y][player->x] = OPEN; // Remove player from old position
        player->x = new_x;
        player->y = new_y;
        dungeon[player->y][player->x] = PLAYER; // Place player in new position
    }
}

int main() {
    srand(time(NULL));

    Player player;
    initialize_dungeon();
    place_player(&player);

    char command;
    printf("Welcome to Happy Dungeon Adventure!\n");
   
    while (1) {
        print_dungeon(&player);
        printf("Move with (WASD) or (Q) to quit: ");
        scanf(" %c", &command);
        
        if (command == 'q') {
            printf("Thanks for playing! Bye!\n");
            break;
        }

        move_player(&player, command);
        if (dungeon[player.y][player.x] == TREASURE) {
            printf("Congratulations! You found the treasure! 🎉\n");
            break;
        }
    }

    return 0;
}