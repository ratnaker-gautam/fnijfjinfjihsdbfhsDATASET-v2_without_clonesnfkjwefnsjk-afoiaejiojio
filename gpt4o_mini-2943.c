//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_TITLE_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
} Room;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].title, "The Enchanted Living Room");
    strcpy(rooms[0].description, "You step into a bright living room filled with laughter from friendly ghosts. They invite you to join in a game of charades!");

    strcpy(rooms[1].title, "The Whimsical Kitchen");
    strcpy(rooms[1].description, "The kitchen smells like cookies! A little ghost chef offers you a freshly baked chocolate chip cookie. Yum!");

    strcpy(rooms[2].title, "The Jolly Library");
    strcpy(rooms[2].title, "Books float around and giggle. They love reading stories with anyone who will listen!");

    strcpy(rooms[3].title, "The Happy Garden");
    strcpy(rooms[3].description, "You find yourself in a beautiful garden filled with blooming flowers and singing birds. A cheerful ghost shows you how to plant flowers!");

    strcpy(rooms[4].title, "The Treasure Room");
    strcpy(rooms[4].description, "Congratulations! You found the treasure room! It is full of glittering jewels and a friendly ghost gives you a gold coin as a reward!");
}

void exploreRoom(Room *room) {
    printf("\nWelcome to %s\n", room->title);
    printf("%s\n", room->description);
}

void enterHauntedHouse() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);
    int choice;
    
    printf("Welcome to the Haunted House Simulator! A place full of joyful spirits and whimsical adventures!\n\n");
    
    do {
        printf("You can explore the following rooms:\n");
        for (int i = 0; i < MAX_ROOMS; i++) {
            printf("%d. %s\n", i + 1, rooms[i].title);
        }
        
        printf("Enter the number of the room to explore (0 to exit): ");
        scanf("%d", &choice);
        
        if (choice > 0 && choice <= MAX_ROOMS) {
            exploreRoom(&rooms[choice - 1]);
        } else if (choice != 0) {
            printf("Please choose a valid room number!\n");
        }
        
    } while (choice != 0);
    
    printf("Thank you for visiting the Haunted House! Until next time, keep smiling!\n");
}

int main() {
    srand(time(0)); // Initialize random seed
    enterHauntedHouse();
    return 0;
}