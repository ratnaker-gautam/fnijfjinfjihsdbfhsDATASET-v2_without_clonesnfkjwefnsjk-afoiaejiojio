//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_HEALTH 10
#define MAX_EXP 10
#define MAX_ENEMIES 5
#define CHAR_EMPTY '.'
#define CHAR_WALL '#'
#define CHAR_PLAYER '@'
#define CHAR_TREASURE 'T'
#define CHAR_ENEMY 'E'

typedef struct {
    int x, y;
    int health, exp;
} player_t;

typedef struct {
    int x, y;
    char type;
} entity_t;

void generate_dungeon(char dungeon[HEIGHT][WIDTH]);
void move_player(player_t *player, char dungeon[HEIGHT][WIDTH], int dx, int dy);
void print_dungeon(char dungeon[HEIGHT][WIDTH], player_t player);

int main() {
    srand(time(NULL));
    char dungeon[HEIGHT][WIDTH];
    generate_dungeon(dungeon);
    player_t player = {5, 5, MAX_HEALTH, 0};

    while (1) {
        print_dungeon(dungeon, player);
        int dx, dy;
        scanf("%d%d", &dx, &dy);
        move_player(&player, dungeon, dx, dy);
    }

    return 0;
}

void generate_dungeon(char dungeon[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (rand() % 2)
                dungeon[i][j] = CHAR_WALL;
            else
                dungeon[i][j] = CHAR_EMPTY;
        }
    }

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (dungeon[x][y] == CHAR_WALL);
        dungeon[x][y] = CHAR_ENEMY;
    }

    for (int i = 0; i < WIDTH / 2; ++i) {
        for (int j = 0; j < HEIGHT / 2; ++j) {
            if (rand() % 2) {
                dungeon[i][j] = CHAR_TREASURE;
                break;
            }
        }
    }
}

void move_player(player_t *player, char dungeon[HEIGHT][WIDTH], int dx, int dy) {
    player->x += dx;
    player->y += dy;

    if (dungeon[player->x][player->y] == CHAR_WALL) {
        printf("You cannot move that way.\n");
        player->x -= dx;
        player->y -= dy;
        return;
    }

    if (dungeon[player->x][player->y] == CHAR_ENEMY) {
        printf("You encountered an enemy!\n");
        // Add enemy AI and combat logic here
    }

    if (dungeon[player->x][player->y] == CHAR_TREASURE) {
        player->exp += 1;
        dungeon[player->x][player->y] = CHAR_EMPTY;
    }

    if (player->health <= 0) {
        printf("You have died.\n");
        exit(0);
    }
}

void print_dungeon(char dungeon[HEIGHT][WIDTH], player_t player) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }

    printf("Health: %d\nExperience: %d\n", player.health, player.exp);
}