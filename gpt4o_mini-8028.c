//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char *name;
    int haunted;
} Room;

typedef struct {
    char *name;
    int fearFactor;
} Item;

void displayIntro() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will explore a creepy house with different rooms.\n");
    printf("Each room may contain items that can either help you or scare you!\n");
    printf("Make your way through with courage and collect items to survive!\n\n");
}

void initializeRooms(Room rooms[]) {
    rooms[0] = (Room){"Living Room", 0};
    rooms[1] = (Room){"Kitchen", 1};
    rooms[2] = (Room){"Bedroom", 1};
    rooms[3] = (Room){"Bathroom", 0};
    rooms[4] = (Room){"Basement", 1};
}

void initItems(Item items[]) {
    items[0] = (Item){"Flashlight", -1};
    items[1] = (Item){"Lucky Charm", -2};
    items[2] = (Item){"Ghost Trap", 5};
}

void hauntRoom(Room room) {
    if(room.haunted) {
        printf("A ghost appears in the %s! You feel chills down your spine...\n", room.name);
    } else {
        printf("The %s looks safe, but who knows what lies beneath?\n", room.name);
    }
}

void collectItems(Item items[], int *playerFear) {
    int itemCount = rand() % MAX_ITEMS + 1; // Random number of items to collect
    printf("You found %d item(s) in this room!\n", itemCount);
    
    for (int i = 0; i < itemCount; i++) {
        int itemIndex = rand() % MAX_ITEMS; // Random item
        printf("You collected: %s\n", items[itemIndex].name);
        *playerFear += items[itemIndex].fearFactor;

        if (items[itemIndex].fearFactor < 0) {
            printf("This item calms your nerves! Fear Factor: %d \n\n", *playerFear);
        } else {
            printf("This item adds to your fear! Fear Factor: %d \n\n", *playerFear);
        }
    }
}

void exploreHouse(Room rooms[], Item items[], int *playerFear) {
    for (int i = 0; i < ROOMS; i++) {
        printf("\nYou entered the %s.\n", rooms[i].name);
        hauntRoom(rooms[i]);
        collectItems(items, playerFear);
        
        if (*playerFear > 10) {
            printf("You are overwhelmed with fear and had to flee the haunted house!\n");
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Room rooms[ROOMS];
    Item items[MAX_ITEMS];
    int playerFear = 0;

    displayIntro();
    initializeRooms(rooms);
    initItems(items);
    exploreHouse(rooms, items, &playerFear);
    
    if (playerFear <= 10) {
        printf("You successfully explored the haunted house and defeated your fears!\n");
    }

    printf("Thanks for playing the Haunted House Simulator!\n");
    return 0;
}