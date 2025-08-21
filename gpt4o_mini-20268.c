//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 6
#define MAX_MONSTERS 3
#define HEALTH_DECREMENT 10

typedef struct {
    char *name;
    int health;
} Monster;

typedef struct {
    char *name;
    Monster *monsters[MAX_MONSTERS];
    int num_monsters;
    int room_number;
} Room;

void initialize_rooms(Room *rooms) {
    rooms[0].name = "The Dark Hallway";
    rooms[1].name = "The Haunted Kitchen";
    rooms[2].name = "The Creepy Bedroom";
    rooms[3].name = "The Spooky Basement";
    rooms[4].name = "The Ghostly Attic";
    rooms[5].name = "The Sinister Library";

    // Initialize monsters in each room
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].num_monsters = rand() % (MAX_MONSTERS + 1);
        rooms[i].room_number = i+1;
        for (int j = 0; j < rooms[i].num_monsters; j++) {
            rooms[i].monsters[j] = malloc(sizeof(Monster));
            rooms[i].monsters[j]->health = 20; // Each monster starts with 20 health
            rooms[i].monsters[j]->name = (char *)malloc(20 * sizeof(char));
            sprintf(rooms[i].monsters[j]->name, "Monster %d", j+1);
        }
    }
}

void free_rooms(Room *rooms) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < rooms[i].num_monsters; j++) {
            free(rooms[i].monsters[j]->name);
            free(rooms[i].monsters[j]);
        }
    }
}

void display_room(Room room) {
    printf("You are now in: %s\n", room.name);
    if (room.num_monsters > 0) {
        printf("Beware! You see the following monsters:\n");
        for (int i = 0; i < room.num_monsters; i++) {
            printf("   %s (Health: %d)\n", room.monsters[i]->name, room.monsters[i]->health);
        }
    } else {
        printf("It seems to be empty... for now.\n");
    }
}

void encounter_monster(Monster *monster, int *player_health) {
    printf("A wild %s approaches!\n", monster->name);
    while (monster->health > 0 && *player_health > 0) {
        printf("You attacked the %s!\n", monster->name);
        monster->health -= HEALTH_DECREMENT;
        if (monster->health > 0) {
            *player_health -= HEALTH_DECREMENT;
            printf("The %s attacks back! Your health is now %d.\n", monster->name, *player_health);
        }
    }
    if (*player_health <= 0) {
        printf("You have been defeated by the %s...\n", monster->name);
    } else {
        printf("You have defeated the %s!\n", monster->name);
    }
}

int main() {
    srand(time(NULL));

    Room rooms[NUM_ROOMS];
    initialize_rooms(rooms);
    
    int player_health = 100;
    int current_room_index = 0;
    char command[20];

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Your health: %d\n", player_health);

    while (player_health > 0) {
        display_room(rooms[current_room_index]);

        if (rooms[current_room_index].num_monsters > 0) {
            for (int i = 0; i < rooms[current_room_index].num_monsters; i++) {
                encounter_monster(rooms[current_room_index].monsters[i], &player_health);
            }
            rooms[current_room_index].num_monsters = 0;  // monsters have been defeated
        }

        printf("What would you like to do? (move, inspect, quit): ");
        scanf("%s", command);

        if (strcmp(command, "move") == 0) {
            current_room_index = (current_room_index + 1) % NUM_ROOMS;  // move to the next room in a loop
            printf("You moved to room %d.\n", current_room_index + 1);
        } else if (strcmp(command, "inspect") == 0) {
            printf("You looked around and found nothing of interest.\n");
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting the Haunted House Simulator. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again!\n");
        }
        
        printf("Your health: %d\n", player_health);
    }

    if (player_health <= 0) {
        printf("Game Over. You were defeated in the haunted house. Better luck next time!\n");
    }

    free_rooms(rooms);
    return 0;
}