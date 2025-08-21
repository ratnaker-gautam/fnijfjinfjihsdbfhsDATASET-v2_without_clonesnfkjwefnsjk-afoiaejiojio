//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_COLS 20
#define MAX_ROWS 20

struct Room {
    int x;
    int y;
    int width;
    int height;
};

struct Level {
    struct Room rooms[MAX_ROOMS];
    int num_rooms;
};

struct Player {
    int x;
    int y;
};

struct Monster {
    int x;
    int y;
};

struct Item {
    int x;
    int y;
    char name[20];
    int value;
};

void move_player(struct Player* player, int dx, int dy) {
    player->x += dx;
    player->y += dy;
}

int attack(struct Monster* monster, struct Player* player) {
    if (player->x == monster->x && player->y == monster->y) {
        return 0;
    }
    return 1;
}

int get_item(struct Item* item, struct Player* player) {
    if (player->x == item->x && player->y == item->y) {
        return 1;
    }
    return 0;
}

void generate_level(struct Level* level) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        level->rooms[i].x = rand() % MAX_COLS;
        level->rooms[i].y = rand() % MAX_ROWS;
        level->rooms[i].width = rand() % (MAX_COLS - 2) + 1;
        level->rooms[i].height = rand() % (MAX_ROWS - 2) + 1;
    }
    level->num_rooms = rand() % MAX_ROOMS;
}

int main() {
    struct Level level;
    struct Player player;
    struct Monster monster;
    struct Item item;

    generate_level(&level);

    player.x = 0;
    player.y = 0;
    monster.x = rand() % MAX_COLS;
    monster.y = rand() % MAX_ROWS;
    item.x = rand() % MAX_COLS;
    item.y = rand() % MAX_ROWS;
    item.name[0] = 'G';
    item.name[1] = 'O';
    item.name[2] = 'L';
    item.name[3] = 'D';
    item.value = 100;

    while (1) {
        printf("Press 1 to move left, 2 to move right, 3 to attack, 4 to get item:\n");
        int choice = getchar();

        if (choice == '1') {
            move_player(&player, -1, 0);
            printf("Player moved left.\n");
        } else if (choice == '2') {
            move_player(&player, 1, 0);
            printf("Player moved right.\n");
        } else if (choice == '3') {
            int result = attack(&monster, &player);
            if (result == 1) {
                printf("Player attacked monster.\n");
                monster.x = rand() % MAX_COLS;
                monster.y = rand() % MAX_ROWS;
            }
        } else if (choice == '4') {
            int result = get_item(&item, &player);
            if (result == 1) {
                printf("Player got item.\n");
                item.x = rand() % MAX_COLS;
                item.y = rand() % MAX_ROWS;
            }
        }

        if (player.x == item.x && player.y == item.y && item.value > 0) {
            item.value -= 1;
        } else if (player.x == monster.x && player.y == monster.y) {
            printf("Player died.\n");
            break;
        }
    }

    return 0;
}