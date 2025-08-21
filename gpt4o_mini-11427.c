//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 5

typedef struct {
    char name[20];
    int health;
} Character;

typedef struct {
    int room_id;
    char monsters[3][20];
    char treasure[20];
} Room;

void initializeRoom(Room *room, int id) {
    room->room_id = id;
    snprintf(room->monsters[0], 20, "Goblin");
    snprintf(room->monsters[1], 20, "Troll");
    snprintf(room->monsters[2], 20, "Spider");
    snprintf(room->treasure, 20, "Gold Coin");
}

void displayRoom(Room *room) {
    printf("\nYou have entered Room %d!\n", room->room_id);
    printf("Monsters lurking around:\n");
    for (int i = 0; i < 3; i++) {
        if (room->monsters[i][0] != '\0')
            printf(" - %s\n", room->monsters[i]);
    }
    printf("Treasure found: %s\n", room->treasure);
}

void encounterMonster(Character *player, char *monster) {
    printf("Oh no! A wild %s appeared!\n", monster);
    player->health -= 10;
    printf("You fought bravely! You now have %d health left.\n", player->health);
}

int main() {
    srand(time(NULL));
    Character player = {"Hero", 100};
    Room rooms[MAX_ROOMS];

    for (int i = 0; i < MAX_ROOMS; i++) {
        initializeRoom(&rooms[i], i + 1);
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        displayRoom(&rooms[i]);

        int monster_encounter = rand() % 3;
        if (rand() % 2) {
            encounterMonster(&player, rooms[i].monsters[monster_encounter]);
        } else {
            printf("You found a safe room with no monsters!\n");
        }

        if (player.health <= 0) {
            printf("Oh no! You have been defeated!\n");
            break;
        }

        printf("Press Enter to continue to the next room...");
        getchar();
    }

    if (player.health > 0) {
        printf("Congratulations! You've explored all the rooms! Your final health: %d\n", player.health);
    }

    return 0;
}