//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_ENEMIES 3

typedef struct {
    char* description;
    int enemyCount;
    int treasure;
} Room;

typedef struct {
    char* name;
    int health;
    int treasureCollected;
} Player;

void enterRoom(Player* player, Room* room) {
    printf("You entered a room: %s\n", room->description);
    if (room->enemyCount > 0) {
        printf("Beware! You are faced with %d enemy(s)!\n", room->enemyCount);
        int outcome = rand() % 2; // Randomly win or lose
        if (outcome) {
            printf("You fought bravely and defeated the enemies!\n");
            player->treasureCollected += room->treasure;
            printf("You collected %d treasure!\n", room->treasure);
        } else {
            printf("You were defeated by the enemies! Game over.\n");
            player->health = 0;  // Player is dead
        }
    } else {
        printf("This room is safe. You found %d treasure!\n", room->treasure);
        player->treasureCollected += room->treasure;
    }
    
    printf("Current treasure: %d\n", player->treasureCollected);
}

int main() {
    srand(time(0)); // Seed for randomness
    
    Player player = {"Adventurer", 100, 0};

    Room rooms[NUM_ROOMS] = {
        {"a dimly lit corridor", rand() % (MAX_ENEMIES + 1), rand() % 10},
        {"a dusty library", rand() % (MAX_ENEMIES + 1), rand() % 10},
        {"a spooky dining hall", rand() % (MAX_ENEMIES + 1), rand() % 10},
        {"a dark cellar", rand() % (MAX_ENEMIES + 1), rand() % 10},
        {"an eerie attic", rand() % (MAX_ENEMIES + 1), rand() % 10}
    };

    printf("Welcome to the Haunted House Simulator!\n");

    while (player.health > 0) {
        for (int i = 0; i < NUM_ROOMS; i++) {
            enterRoom(&player, &rooms[i]);
            if (player.health <= 0) {
                break; // Player is dead, exit the loop
            }
        }
        
        if (player.health > 0) {
            printf("You have reached the end of the haunted house. Total treasure collected: %d\n", player.treasureCollected);
            break; // Exit after finishing all rooms and still alive
        }
    }

    if (player.health <= 0) {
        printf("Your adventure has ended in tragedy. Better luck next time, brave adventurer.\n");
    }

    return 0;
}