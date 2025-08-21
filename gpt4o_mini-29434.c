//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 30
#define EVENT_DESC_LENGTH 100

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char event[EVENT_DESC_LENGTH];
    int dangerLevel;
} Room;

typedef struct {
    char name[50];
    int health;
    int scareFactor;
    int roomIndex;
} Player;

void initRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Spooky Living Room");
    strcpy(rooms[0].event, "A ghost suddenly appears and scares you!");
    rooms[0].dangerLevel = 5;

    strcpy(rooms[1].name, "Creepy Basement");
    strcpy(rooms[1].event, "You hear strange noises, and a zombie jumps out!");
    rooms[1].dangerLevel = 7;

    strcpy(rooms[2].name, "Dark Hallway");
    strcpy(rooms[2].event, "You stumble upon an eerie portrait that follows you!");
    rooms[2].dangerLevel = 4;

    strcpy(rooms[3].name, "Foggy Garden");
    strcpy(rooms[3].event, "A witch appears and casts a terrifying spell!");
    rooms[3].dangerLevel = 8;

    strcpy(rooms[4].name, "Haunted Attic");
    strcpy(rooms[4].event, "You find a cursed mirror that reflects your worst fears!");
    rooms[4].dangerLevel = 6;
}

void initPlayer(Player *player) {
    printf("Enter your name: ");
    scanf("%49s", player->name);
    player->health = 100;
    player->scareFactor = 0;
    player->roomIndex = 0;  // Start in the first room
}

void displayRoom(const Room *room) {
    printf("You are in: %s\n", room->name);
}

void encounterEvent(Player *player, Room *room) {
    printf("%s\n", room->event);
    
    // Simulate a scary encounter
    int outcome = rand() % 10 + 1; // Random outcome between 1 and 10

    if (outcome <= room->dangerLevel) {
        printf("You got scared!\n");
        player->health -= 20;
        player->scareFactor += room->dangerLevel;
    } else {
        printf("You bravely faced the fear!\n");
        player->scareFactor += room->dangerLevel / 2;
    }

    if (player->health <= 0) {
        printf("You fainted from fear! Game over.\n");
        exit(0);
    }
}

void travelRooms(Room rooms[], Player *player) {
    int choice;
    while (1) {
        displayRoom(&rooms[player->roomIndex]);
        printf("Your Health: %d | Scare Factor: %d\n", player->health, player->scareFactor);
        printf("Choose your next room (1-%d) or 0 to exit: ", MAX_ROOMS);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting the haunted house, brave player!\n");
            break;
        } else if (choice >= 1 && choice <= MAX_ROOMS) {
            player->roomIndex = choice - 1; // Update room index
            encounterEvent(player, &rooms[player->roomIndex]);
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Room rooms[MAX_ROOMS];
    Player player;

    initRooms(rooms);
    initPlayer(&player);
    travelRooms(rooms, &player);
    
    return 0;
}