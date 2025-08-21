//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    char description[256];
} Room;

void display_room(Room room) {
    printf("\nYou are in the %s.\n", room.name);
    printf("%s\n", room.description);
}

void enter_hall(Room *room) {
    strcpy(room->name, "Hall");
    strcpy(room->description, "The walls are lined with portraits of previous inhabitants. The eyes seem to follow you.");
}

void enter_kitchen(Room *room) {
    strcpy(room->name, "Kitchen");
    strcpy(room->description, "The smell of something rotten fills the air. A pot of mysterious stew boils on the stove.");
}

void enter_basement(Room *room) {
    strcpy(room->name, "Basement");
    strcpy(room->description, "It's damp and dark down here. You hear faint whispers echoing in the distance.");
}

void enter_library(Room *room) {
    strcpy(room->name, "Library");
    strcpy(room->description, "Bookshelves tower over you, filled with dusty tomes. One book seems to glow eerily.");
}

void enter_garage(Room *room) {
    strcpy(room->name, "Garage");
    strcpy(room->name, "The garage is a mess. Old tools are scattered everywhere and a chill runs down your spine.");
}

int main() {
    Room rooms[MAX_ROOMS];
    int current_room = 0;
    
    // Initialize rooms with their functions
    enter_hall(&rooms[0]);
    enter_kitchen(&rooms[1]);
    enter_basement(&rooms[2]);
    enter_library(&rooms[3]);
    enter_garage(&rooms[4]);
    
    char choice;
    
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Prepare yourself for a spooky adventure...\n");
    
    while (1) {
        display_room(rooms[current_room]);
        
        printf("Where do you want to go? (h: Hall, k: Kitchen, b: Basement, l: Library, g: Garage, q: Quit): ");
        choice = getchar();
        getchar(); // consume newline character
        
        switch (choice) {
            case 'h':
                current_room = 0; break;
            case 'k':
                current_room = 1; break;
            case 'b':
                current_room = 2; break;
            case 'l':
                current_room = 3; break;
            case 'g':
                current_room = 4; break;
            case 'q':
                printf("Thanks for playing! Goodbye.\n");
                return 0;
            default:
                printf("Invalid choice. Please choose again.\n");
        }
        
        if (rand() % 3 == 0) {
            printf("Suddenly, something spooky happens!\n");
            switch (current_room) {
                case 0: 
                    printf("A hidden door opens in the Hall, revealing a ghostly figure!\n"); 
                    break;
                case 1:
                    printf("The pot of stew boils over, spilling a green liquid everywhere!\n");
                    break;
                case 2: 
                    printf("A bat swoops down from the ceiling, shrieking as it goes!\n");
                    break;
                case 3: 
                    printf("The glowing book flies off the shelf and lands at your feet!\n");
                    break;
                case 4: 
                    printf("A toolbox falls off a shelf, the sound echoing in the silence!\n");
                    break;
            }
        } else {
            printf("The atmosphere remains eerily quiet...\n");
        }
    }
    return 0;
}