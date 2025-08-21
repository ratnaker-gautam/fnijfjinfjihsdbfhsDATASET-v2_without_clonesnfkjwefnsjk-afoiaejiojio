//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_CHARACTER_NAME 20

typedef struct {
    char name[MAX_CHARACTER_NAME];
    int fear_level;
} Player;

typedef struct {
    char description[100];
    int has_monster;
} Room;

void initialize_rooms(Room rooms[]) {
    strcpy(rooms[0].description, "A dark and eerie entrance hall filled with cobwebs.");
    rooms[0].has_monster = 1;
    
    strcpy(rooms[1].description, "A dusty library with books that whisper secrets.");
    rooms[1].has_monster = 0;

    strcpy(rooms[2].description, "A creepy hallway with paintings that seem to watch you.");
    rooms[2].has_monster = 1;

    strcpy(rooms[3].description, "A chilling kitchen with skeletons hanging from the ceiling.");
    rooms[3].has_monster = 1;

    strcpy(rooms[4].description, "An old bedroom where the bed shakes with unseen force.");
    rooms[4].has_monster = 0;

    strcpy(rooms[5].description, "A haunted attic filled with broken toys.");
    rooms[5].has_monster = 1;

    strcpy(rooms[6].description, "A dark cellar with mysterious shadows lurking.");
    rooms[6].has_monster = 1;

    strcpy(rooms[7].description, "A ghostly garden with flowers that seem to bleed.");
    rooms[7].has_monster = 0;

    strcpy(rooms[8].description, "A dungeon filled with eerie sounds and whispers.");
    rooms[8].has_monster = 1;

    strcpy(rooms[9].description, "The exit - but is it really safe?");
    rooms[9].has_monster = 0;
}

void display_room(Player *player, Room *current_room) {
    printf("\nYou enter: %s\n", current_room->description);
    if (current_room->has_monster) {
        printf("A monster is lurking here!\n");
        player->fear_level += rand() % 30 + 1;
        printf("Your fear level is now: %d\n", player->fear_level);
    }
}

void take_action(Player *player, Room *current_room) {
    char action[10];
    printf("\nWhat would you like to do? (run, stay, or escape): ");
    scanf("%s", action);

    if (strcmp(action, "run") == 0) {
        printf("You ran away!\n");
        player->fear_level += 5; 
    } else if (strcmp(action, "stay") == 0) {
        printf("You decided to stay and face your fears.\n");
    } else if (strcmp(action, "escape") == 0) {
        printf("You attempt to escape the haunted house!\n");
        if (player->fear_level > 50) {
            printf("Your fear paralyzed you! You couldn't escape.\n");
            player->fear_level += 10; 
        } else {
            printf("You found the escape!\n");
            exit(0);
        }
    } else {
        printf("Invalid action! Try again.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Player player;
    strcpy(player.name, "Brave Adventurer");
    player.fear_level = 0;

    Room rooms[MAX_ROOMS];
    initialize_rooms(rooms);

    int current_room_index = 0;
    while (1) {
        display_room(&player, &rooms[current_room_index]);
        take_action(&player, &rooms[current_room_index]);

        // Move to the next room or wrap around
        current_room_index = (current_room_index + 1) % MAX_ROOMS;

        // If player's fear level reaches a threshold, end the game
        if (player.fear_level >= 100) {
            printf("\nYour fear has overtaken you! You fainted in the haunted house...\n");
            exit(0);
        }

        // Pause to create tension
        sleep(2);
    }

    return 0;
}