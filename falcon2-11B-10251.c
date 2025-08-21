//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
// Rogue-like Game with Procedural Generation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 20
#define COLS 40
#define WIDTH 80
#define HEIGHT 25
#define MAX_HP 100
#define MAX_STR 10
#define MAX_DEX 5
#define MAX_INT 5
#define MAX_LUCK 5

typedef struct {
    char name[20];
    int hp;
    int strength;
    int dexterity;
    int intelligence;
    int luck;
} Player;

void generate_room(Player* player, char grid[ROWS][COLS], int* width, int* height, int x, int y) {
    grid[y][x] = '#';
    if (y > 0 && y < ROWS-1 && grid[y-1][x] == '.') {
        grid[y-1][x] = '#';
        generate_room(player, grid, width, height, x, y-1);
    }
    if (x > 0 && x < COLS-1 && grid[y][x-1] == '.') {
        grid[y][x-1] = '#';
        generate_room(player, grid, width, height, x-1, y);
    }
}

void generate_map(Player* player, char grid[ROWS][COLS]) {
    srand(time(0));
    int width = 0, height = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == '#') {
                generate_room(player, grid, &width, &height, j, i);
            }
        }
    }
}

int main() {
    Player player;
    memset(&player, 0, sizeof(Player));
    player.name[0] = 'A';
    player.name[1] = 'r';
    player.name[2] = 'c';
    player.name[3] = 'h';
    player.name[4] = 't';
    player.name[5] = '_';
    player.name[6] = 'w';
    player.name[7] = 'o';
    player.name[8] = 'r';
    player.name[9] = 'l';
    player.name[10] = 'd';
    player.name[11] = '!';
    player.name[12] = '\0';
    player.hp = MAX_HP;
    player.strength = MAX_STR;
    player.dexterity = MAX_DEX;
    player.intelligence = MAX_INT;
    player.luck = MAX_LUCK;

    char grid[ROWS][COLS];
    memset(grid, '.', sizeof(grid));
    generate_map(&player, grid);

    printf("Welcome to the Rogue-like Game!\n");
    printf("Name: %s\n", player.name);
    printf("HP: %d\n", player.hp);
    printf("Strength: %d\n", player.strength);
    printf("Dexterity: %d\n", player.dexterity);
    printf("Intelligence: %d\n", player.intelligence);
    printf("Luck: %d\n", player.luck);

    char c;
    while (1) {
        printf("> ");
        scanf("%c", &c);
        if (c == 'q') {
            break;
        }
        if (c == 'n') {
            printf("You move north.\n");
        }
        if (c =='s') {
            printf("You move south.\n");
        }
        if (c == 'e') {
            printf("You move east.\n");
        }
        if (c == 'w') {
            printf("You move west.\n");
        }
        if (c == 'i') {
            printf("You examine your surroundings.\n");
        }
        if (c == 'f') {
            printf("You fight a monster.\n");
        }
        if (c == 'g') {
            printf("You use a potion.\n");
        }
        if (c == 'l') {
            printf("You look for treasure.\n");
        }
        if (c == 'r') {
            printf("You rest to regain your strength.\n");
        }
        if (c == 'c') {
            printf("You cast a spell.\n");
        }
        if (c == 'h') {
            printf("You open your inventory.\n");
        }
    }

    return 0;
}