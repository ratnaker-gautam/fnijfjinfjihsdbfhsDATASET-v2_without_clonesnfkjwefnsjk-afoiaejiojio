//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOM 1000

// Room struct
struct Room {
    char *name;
    bool has_monster;
    bool has_treasure;
};

// Monster struct
struct Monster {
    char *name;
    int health;
};

// Treasure struct
struct Treasure {
    char *name;
    int value;
};

// Initialize game
void init_game() {
    srand(time(NULL));

    // Generate map
    char map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    // Generate rooms
    struct Room rooms[MAX_ROOM];
    for (int i = 0; i < MAX_ROOM; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char name[10];
        sprintf(name, "%d,%d", x, y);
        rooms[i].name = name;
        rooms[i].has_monster = rand() % 2 == 0;
        rooms[i].has_treasure = rand() % 2 == 0;
    }

    // Generate monsters
    struct Monster monsters[MAX_ROOM];
    for (int i = 0; i < MAX_ROOM; i++) {
        monsters[i].name = "Orc";
        monsters[i].health = rand() % 5 + 5;
    }

    // Generate treasures
    struct Treasure treasures[MAX_ROOM];
    for (int i = 0; i < MAX_ROOM; i++) {
        treasures[i].name = "Gold";
        treasures[i].value = rand() % 5 + 5;
    }

    // Print map
    printf(" <--- MAP --->\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Print rooms
    printf(" <--- ROOMS --->\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        printf("Room %d: %s\n", i, rooms[i].name);
        if (rooms[i].has_monster) {
            printf("Monsters: %s (Health: %d)\n", monsters[i].name, monsters[i].health);
        }
        if (rooms[i].has_treasure) {
            printf("Treasures: %s (Value: %d)\n", treasures[i].name, treasures[i].value);
        }
    }

    // Print monsters
    printf(" <--- MONSTERS --->\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        printf("Monsters: %s (Health: %d)\n", monsters[i].name, monsters[i].health);
    }

    // Print treasures
    printf(" <--- TREASURES --->\n");
    for (int i = 0; i < MAX_ROOM; i++) {
        printf("Treasures: %s (Value: %d)\n", treasures[i].name, treasures[i].value);
    }
}

// Main function
int main() {
    init_game();
    return 0;
}