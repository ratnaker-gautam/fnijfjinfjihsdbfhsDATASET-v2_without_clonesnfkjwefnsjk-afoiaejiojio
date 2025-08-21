//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 10
#define MAX_ITEMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    int health;
} Player;

typedef struct {
    Position pos;
    char symbol;
} Monster;

typedef struct {
    Position pos;
    char symbol;
    int value;
} Item;

Player player;
Monster monsters[MAX_MONSTERS];
Item items[MAX_ITEMS];
int monster_count = 0;
int item_count = 0;

void initialize_game() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT / 2;
    player.symbol = '@';
    player.health = 100;

    srand(time(NULL));
}

void spawn_monsters() {
    while (monster_count < MAX_MONSTERS) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (!((x == player.pos.x && y == player.pos.y))) {
            monsters[monster_count].pos.x = x;
            monsters[monster_count].pos.y = y;
            monsters[monster_count].symbol = 'M';
            monster_count++;
        }
    }
}

void spawn_items() {
    while (item_count < MAX_ITEMS) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (!((x == player.pos.x && y == player.pos.y))) {
            items[item_count].pos.x = x;
            items[item_count].pos.y = y;
            items[item_count].symbol = '!';
            items[item_count].value = rand() % 20 + 1; // Random item value
            item_count++;
        }
    }
}

void draw() {
    system("clear"); // Clear the console

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.pos.x && y == player.pos.y) {
                printf("%c", player.symbol);
            } else {
                int printed = 0;
                for (int i = 0; i < monster_count; i++) {
                    if (monsters[i].pos.x == x && monsters[i].pos.y == y) {
                        printf("%c", monsters[i].symbol);
                        printed = 1;
                    }
                }
                for (int j = 0; j < item_count; j++) {
                    if (items[j].pos.x == x && items[j].pos.y == y) {
                        printf("%c", items[j].symbol);
                        printed = 1;
                    }
                }
                if (!printed) printf('.');
            }
        }
        printf("\n");
    }

    printf("Health: %d\n", player.health);
}

void move_player(char input) {
    switch (input) {
        case 'w': player.pos.y = (player.pos.y > 0) ? player.pos.y - 1 : 0; break;
        case 's': player.pos.y = (player.pos.y < HEIGHT - 1) ? player.pos.y + 1 : HEIGHT - 1; break;
        case 'a': player.pos.x = (player.pos.x > 0) ? player.pos.x - 1 : 0; break;
        case 'd': player.pos.x = (player.pos.x < WIDTH - 1) ? player.pos.x + 1 : WIDTH - 1; break;
    }
}

void check_item() {
    for (int i = 0; i < item_count; i++) {
        if (items[i].pos.x == player.pos.x && items[i].pos.y == player.pos.y) {
            player.health += items[i].value;
            items[i] = items[--item_count]; // Remove item
            break;
        }
    }
}

void check_monster() {
    for (int i = 0; i < monster_count; i++) {
        if (monsters[i].pos.x == player.pos.x && monsters[i].pos.y == player.pos.y) {
            player.health -= 10; // Take damage from monster
            monsters[i] = monsters[--monster_count]; // Remove monster
            break;
        }
    }
}

int main() {
    initialize_game();
    spawn_monsters();
    spawn_items();

    char input;
    while (player.health > 0) {
        draw();
        printf("Move (W/A/S/D): ");
        scanf(" %c", &input);
        move_player(input);
        check_item();
        check_monster();
    }

    printf("Game over! You were too paranoid to survive...\n");
    return 0;
}