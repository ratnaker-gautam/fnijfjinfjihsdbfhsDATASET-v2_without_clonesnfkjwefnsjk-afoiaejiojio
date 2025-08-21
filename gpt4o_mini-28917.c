//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_PLAYER_NAME 50

typedef struct {
    char description[100];
    int monster_present;
} Room;

typedef struct {
    char name[MAX_PLAYER_NAME];
    int health;
    int score;
    Room rooms[MAX_ROOMS];
    int current_room;
} Player;

void initialize_rooms(Player *player) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        sprintf(player->rooms[i].description, "Room %d: A spooky room with eerie sounds.", i + 1);
        player->rooms[i].monster_present = rand() % 2; // Randomly place a monster (0 or 1)
    }
}

void display_room(const Player *player) {
    printf("\nYou are currently in: %s\n", player->rooms[player->current_room].description);
    if (player->rooms[player->current_room].monster_present) {
        printf("A monster is lurking here! Prepare for battle!\n");
    }
}

void battle(Player *player) {
    // Simple battle simulation
    int monster_damage = rand() % 20 + 1; // Monster can deal between 1 to 20 damage
    printf("The monster attacks you for %d damage!\n", monster_damage);
    player->health -= monster_damage;
    
    if (player->health <= 0) {
        printf("You have been defeated by the monster...\n");
        player->health = 0;
    } else {
        printf("You fought bravely! Your current health is: %d\n", player->health);
        player->score += 10; // Gain score for survival
    }
}

void move_to_next_room(Player *player) {
    if (player->current_room < MAX_ROOMS - 1) {
        player->current_room++;
    } else {
        printf("You have reached the final room! Can't move further.\n");
    }
}

void display_status(const Player *player) {
    printf("\nPlayer Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Score: %d\n", player->score);
}

void play_game(Player *player) {
    char choice;
    while (player->health > 0) {
        display_room(player);
        display_status(player);
        
        printf("\nWhat would you like to do? (b: battle, m: move, q: quit): ");
        scanf(" %c", &choice);

        switch (choice) {
            case 'b':
                if (player->rooms[player->current_room].monster_present) {
                    battle(player);
                    // The monster is defeated after a battle
                    player->rooms[player->current_room].monster_present = 0;
                } else {
                    printf("No monster here. You can only fight in rooms with monsters!\n");
                }
                break;

            case 'm':
                move_to_next_room(player);
                break;

            case 'q':
                printf("Quitting the game. Thanks for playing!\n");
                return;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    printf("Game Over! Your final score is: %d\n", player->score);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Player player;
    player.health = 100;
    player.score = 0;
    player.current_room = 0;

    printf("Enter your player name: ");
    fgets(player.name, MAX_PLAYER_NAME, stdin);
    strtok(player.name, "\n"); // Remove newline character from input

    initialize_rooms(&player);
    
    printf("Welcome to the Haunted House Simulator, %s!\n", player.name);
    play_game(&player);

    return 0;
}