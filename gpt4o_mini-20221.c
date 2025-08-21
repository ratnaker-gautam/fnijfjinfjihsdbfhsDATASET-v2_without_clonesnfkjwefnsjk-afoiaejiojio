//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define NUM_ROOMS 5

typedef struct {
    char* description;
    int dangerLevel;
    int healthImpact;
} Room;

void printWelcomeMessage() {
    printf("=======================================\n");
    printf("          Haunted House Game          \n");
    printf("=======================================\n");
    printf("Welcome to the haunted house! \n");
    printf("You must navigate through the rooms and face shocking encounters.\n");
    printf("Your goal is to survive and find the exit!\n\n");
}

Room createRoom(const char* description, int dangerLevel, int healthImpact) {
    Room room;
    room.description = description;
    room.dangerLevel = dangerLevel;
    room.healthImpact = healthImpact;
    return room;
}

void displayRoom(Room room) {
    printf("You enter a room: %s\n", room.description);
    printf("Danger Level: %d\n", room.dangerLevel);
}

void encounter(Room room, int* health) {
    printf("------------------------------------------------\n");
    if (room.dangerLevel > 0) {
        printf("A shocking surprise awaits!\n");
        *health += room.healthImpact;
        if (*health <= 0) {
            printf("You were overwhelmed by the fear! You fainted!\n");
        } else {
            printf("You managed to withstand the surprise but lost %d health points.\n", -room.healthImpact);
        }
    } else {
        printf("The room seems safe. You breathe a sigh of relief.\n");
    }
    printf("Your current health: %d\n", *health);
    printf("------------------------------------------------\n");
}

int main() {
    srand(time(NULL));
    int health = MAX_HEALTH;
    int roomIndex = 0;
    
    printWelcomeMessage();

    Room rooms[NUM_ROOMS];
    rooms[0] = createRoom("A dusty old hallway", rand() % 2, -(rand() % 20 + 1));
    rooms[1] = createRoom("A room filled with eerie paintings", rand() % 2, -(rand() % 20 + 1));
    rooms[2] = createRoom("A dark and foggy chamber", rand() % 2, -(rand() % 20 + 1));
    rooms[3] = createRoom("An abandoned kitchen", rand() % 2, -(rand() % 20 + 1));
    rooms[4] = createRoom("A crypt with unsettling echoes", rand() % 2, -(rand() % 20 + 1));

    while (health > 0 && roomIndex < NUM_ROOMS) {
        displayRoom(rooms[roomIndex]);
        encounter(rooms[roomIndex], &health);
        
        if (health <= 0) {
            break;
        }

        roomIndex++;
        if (roomIndex < NUM_ROOMS) {
            printf("Moving to the next room...\n\n");
        }
    }

    if (health > 0) {
        printf("Congratulations! You survived the haunted house with %d health points left!\n", health);
    } else {
        printf("Game Over. You did not survive the haunted house.\n");
    }

    return 0;
}