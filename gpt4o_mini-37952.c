//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ENEMIES 3
#define MAX_TREASURES 3
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Player;

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[NAME_LENGTH];
    int value;
} Treasure;

typedef struct {
    char description[256];
    Enemy enemies[MAX_ENEMIES];
    Treasure treasures[MAX_TREASURES];
    int enemy_count;
    int treasure_count;
} Room;

Room dungeon[MAX_ROOMS];
Player player;
int current_room = 0;

// Function declarations
void initialize_game();
void print_room_description();
void player_action();
void fight_enemy(Enemy *enemy);
int find_treasure();
void move_to_room(int room_index);
void show_status();

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_game();

    while (1) {
        print_room_description();
        player_action();
        show_status();

        if (player.health <= 0) {
            printf("You have been defeated. Game Over!\n");
            break;
        }
    }
    return 0;
}

void initialize_game() {
    // Initialize player
    strcpy(player.name, "Hero");
    player.health = 100;
    player.attack = 10;

    // Initialize rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(dungeon[i].description, "You are in room %d. There's a creepy atmosphere.", i + 1);
        
        // Randomly add enemies
        dungeon[i].enemy_count = rand() % (MAX_ENEMIES + 1);
        for (int j = 0; j < dungeon[i].enemy_count; j++) {
            sprintf(dungeon[i].enemies[j].name, "Monster %d", j + 1);
            dungeon[i].enemies[j].health = 50 + rand() % 51;
            dungeon[i].enemies[j].attack = 5 + rand() % 6;
        }
        
        // Randomly add treasures
        dungeon[i].treasure_count = rand() % (MAX_TREASURES + 1);
        for (int j = 0; j < dungeon[i].treasure_count; j++) {
            sprintf(dungeon[i].treasures[j].name, "Gold Coin %d", j + 1);
            dungeon[i].treasures[j].value = 10 + rand() % 21;
        }
    }
}

void print_room_description() {
    printf("%s\n", dungeon[current_room].description);
    if (dungeon[current_room].enemy_count > 0) {
        for (int i = 0; i < dungeon[current_room].enemy_count; i++) {
            printf("There is a %s with %d health.\n", dungeon[current_room].enemies[i].name, dungeon[current_room].enemies[i].health);
        }
    }
    if (dungeon[current_room].treasure_count > 0) {
        for (int j = 0; j < dungeon[current_room].treasure_count; j++) {
            printf("You see a %s worth %d gold!\n", dungeon[current_room].treasures[j].name, dungeon[current_room].treasures[j].value);
        }
    }
}

void player_action() {
    char action[10];
    printf("What will you do? (attack, search, move, status): ");
    scanf("%s", action);

    if (strcmp(action, "attack") == 0) {
        if (dungeon[current_room].enemy_count > 0) {
            fight_enemy(&dungeon[current_room].enemies[0]); // Attack the first enemy
        } else {
            printf("There are no enemies to attack!\n");
        }
    } else if (strcmp(action, "search") == 0) {
        find_treasure();
    } else if (strcmp(action, "move") == 0) {
        int room_index;
        printf("Which room do you want to move to (1-%d)? ", MAX_ROOMS);
        scanf("%d", &room_index);
        move_to_room(room_index - 1);
    } else if (strcmp(action, "status") == 0) {
        show_status();
    } else {
        printf("Invalid action. Try again.\n");
    }
}

void fight_enemy(Enemy *enemy) {
    printf("You attack the %s!\n", enemy->name);
    enemy->health -= player.attack;
    if (enemy->health > 0) {
        printf("%s attacks you back!\n", enemy->name);
        player.health -= enemy->attack;
    } else {
        printf("You defeated the %s!\n", enemy->name);
        dungeon[current_room].enemy_count--;
    }
}

int find_treasure() {
    if (dungeon[current_room].treasure_count > 0) {
        int treasure_index = rand() % dungeon[current_room].treasure_count;
        printf("You found a %s worth %d gold!\n", dungeon[current_room].treasures[treasure_index].name, dungeon[current_room].treasures[treasure_index].value);
        dungeon[current_room].treasures[treasure_index].value = 0; // Treasure found, remove it
        dungeon[current_room].treasure_count--;
        return 1;
    }
    printf("No treasures in this room.\n");
    return 0;
}

void move_to_room(int room_index) {
    if (room_index >= 0 && room_index < MAX_ROOMS) {
        current_room = room_index;
        printf("You move to room %d.\n", room_index + 1);
    } else {
        printf("Invalid room number.\n");
    }
}

void show_status() {
    printf("Player: %s | Health: %d\n", player.name, player.health);
}