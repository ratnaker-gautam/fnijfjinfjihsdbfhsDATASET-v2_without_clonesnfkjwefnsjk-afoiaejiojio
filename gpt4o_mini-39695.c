//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define ROOM_DESC_LENGTH 100
#define MAX_ITEM_LENGTH 30

typedef struct {
    char description[ROOM_DESC_LENGTH];
    char item[MAX_ITEM_LENGTH];
    int isVisited;
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You enter a softly lit hallway adorned with paintings of serene landscapes.");
    strcpy(rooms[0].item, "a glowing flower");
    rooms[0].isVisited = 0;

    strcpy(rooms[1].description, "You're in a peaceful library filled with shelves of books.");
    strcpy(rooms[1].item, "a magical book");
    rooms[1].isVisited = 0;

    strcpy(rooms[2].description, "You find yourself in a tranquil garden surrounded by gentle sounds of nature.");
    strcpy(rooms[2].item, "a whispering breeze");
    rooms[2].isVisited = 0;

    strcpy(rooms[3].description, "A serene pond reflects the moonlight, creating a calm atmosphere.");
    strcpy(rooms[3].item, "a silver fish");
    rooms[3].isVisited = 0;

    strcpy(rooms[4].description, "In a cozy room, soft music plays on a vintage record player.");
    strcpy(rooms[4].item, "a vintage record");
    rooms[4].isVisited = 0;
}

void visitRoom(Room *room) {
    if (!room->isVisited) {
        printf("%s\n", room->description);
        printf("You notice %s here.\n", room->item);
        room->isVisited = 1;
    } else {
        printf("You've been here before, the tranquility still lingers in the air.\n");
    }
}

void playGame() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    
    int currentRoom = 0;
    char command[10];
    
    printf("Welcome to the Peaceful Haunted House Simulator!\n");
    printf("As you explore, type 'next' to move to the next room or 'exit' to leave the peaceful experience.\n");
    
    while (1) {
        visitRoom(&rooms[currentRoom]);
        
        printf("\nWhat would you like to do? (next / exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "next") == 0) {
            currentRoom++;
            if (currentRoom >= MAX_ROOMS) {
                printf("You've explored all the rooms. Thank you for visiting the peaceful haunted house!\n");
                break;
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("You have chosen to exit the peaceful haunted house experience. Until next time!\n");
            break;
        } else {
            printf("Invalid command. Please type 'next' or 'exit'.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}