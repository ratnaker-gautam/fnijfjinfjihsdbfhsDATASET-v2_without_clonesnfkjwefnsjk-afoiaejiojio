//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_MONSTERS 3
#define MAX_ITEMS 5

typedef struct {
    char *name;
    char *description;
    int hasMonster;
    int hasItem;
} Room;

typedef struct {
    char *name;
    char *description;
} Monster;

typedef struct {
    char *name;
    char *description;
} Item;

Room rooms[MAX_ROOMS];
Monster monsters[MAX_MONSTERS];
Item items[MAX_ITEMS];

void initializeRooms() {
    rooms[0] = (Room){"Entrance Hall", "You stand in a dimly lit hall, cobwebs hang from the chandelier.", 1, 1};
    rooms[1] = (Room){"Kitchen", "The kitchen smells of decay. A table is overturned and pots are scattered.", 0, 1};
    rooms[2] = (Room){"Library", "Dusty books line the shelves. You hear whispers in the shadows.", 1, 0};
    rooms[3] = (Room){"Bedroom", "The bed is unkempt, and a chilling breeze sweeps through the room.", 0, 1};
    rooms[4] = (Room){"Cellar", "Dark and damp, the depths of the cellar hold many secrets.", 1, 0};
}

void initializeMonsters() {
    monsters[0] = (Monster){"Ghost", "A wailing specter with hollow eyes."};
    monsters[1] = (Monster){"Zombie", "A reanimated corpse dragging its feet."};
    monsters[2] = (Monster){"Vampire", "A bat-like creature lurking in the shadows."};
}

void initializeItems() {
    items[0] = (Item){"Flashlight", "Illuminates your path in the darkness."};
    items[1] = (Item){"Knife", "A sharp blade - perhaps for defense."};
    items[2] = (Item){"Key", "A rusted key that might open a locked door."};
    items[3] = (Item){"Map", "A crudely drawn map of the haunted house."};
    items[4] = (Item){"Potion", "A mysterious vial, it might heal you if you're hurt."};
}

void visitRoom(int roomIndex) {
    printf("You have entered: %s\n", rooms[roomIndex].name);
    printf("%s\n", rooms[roomIndex].description);
    
    if (rooms[roomIndex].hasMonster) {
        int monsterIndex = rand() % MAX_MONSTERS;
        printf("A terrifying %s appears!\n", monsters[monsterIndex].name);
        printf("%s\n", monsters[monsterIndex].description);
        printf("You flee in terror!\n");
    } else {
        if (rooms[roomIndex].hasItem) {
            int itemIndex = rand() % MAX_ITEMS;
            printf("You found a %s!\n", items[itemIndex].name);
            printf("%s\n", items[itemIndex].description);
        } else {
            printf("This room seems empty.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    char choice;
    int currentRoom = 0;

    initializeRooms();
    initializeMonsters();
    initializeItems();
    
    printf("Welcome to the Haunted House Simulator!\n");
    
    while (1) {
        visitRoom(currentRoom);

        printf("Move to (n)ext room or (e)xit? ");
        choice = getchar();
        getchar(); // consume newline

        if (choice == 'e') {
            printf("You have chosen to exit the haunted house. Goodbye!\n");
            break;
        } else if (choice == 'n') {
            if (currentRoom < MAX_ROOMS - 1) {
                currentRoom++;
            } else {
                printf("No more rooms to explore.\n");
            }
        } else {
            printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}