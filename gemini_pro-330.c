//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// House constants
#define ROOMS 10
#define MAX_OBJECTS 10

// Object types
typedef enum {
    OBJECT_DOOR,
    OBJECT_WINDOW,
    OBJECT_CHAIR,
    OBJECT_TABLE,
    OBJECT_BED,
    OBJECT_LAMP,
    OBJECT_BOOKCASE,
    OBJECT_PAINTING,
    OBJECT_RUG,
    OBJECT_STATUE
} ObjectType;

// Object structure
typedef struct {
    ObjectType type;
    char *name;
    int x, y;
} Object;

// Room structure
typedef struct {
    int id;
    char *name;
    Object objects[MAX_OBJECTS];
    int num_objects;
} Room;

// Global variables
Room house[ROOMS];
int current_room = 0;

// Function prototypes
void init_house();
void print_house();
void move_player(int direction);
void interact_with_object(Object *object);

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the house
    init_house();

    // Print the house
    print_house();

    // Game loop
    while (1) {
        // Get the player's input
        char input;
        printf("> ");
        scanf(" %c", &input);

        // Move the player
        switch (input) {
            case 'n':
                move_player(0);
                break;
            case 's':
                move_player(1);
                break;
            case 'e':
                move_player(2);
                break;
            case 'w':
                move_player(3);
                break;
            case 'l':
                interact_with_object(&house[current_room].objects[0]);
                break;
            case 'q':
                exit(0);
        }

        // Print the house
        print_house();
    }

    return 0;
}

// Initialize the house
void init_house() {
    // Create the rooms
    for (int i = 0; i < ROOMS; i++) {
        house[i].id = i;
        house[i].name = malloc(10);
        sprintf(house[i].name, "Room %d", i);
        house[i].num_objects = 0;
    }

    // Create the objects
    Object objects[] = {
        { OBJECT_DOOR, "Door", 0, 0 },
        { OBJECT_WINDOW, "Window", 1, 0 },
        { OBJECT_CHAIR, "Chair", 2, 0 },
        { OBJECT_TABLE, "Table", 3, 0 },
        { OBJECT_BED, "Bed", 4, 0 },
        { OBJECT_LAMP, "Lamp", 5, 0 },
        { OBJECT_BOOKCASE, "Bookcase", 6, 0 },
        { OBJECT_PAINTING, "Painting", 7, 0 },
        { OBJECT_RUG, "Rug", 8, 0 },
        { OBJECT_STATUE, "Statue", 9, 0 }
    };

    // Place the objects in the rooms
    for (int i = 0; i < sizeof(objects) / sizeof(Object); i++) {
        int room = rand() % ROOMS;
        house[room].objects[house[room].num_objects++] = objects[i];
    }
}

// Print the house
void print_house() {
    // Print the current room
    printf("You are in %s.\n", house[current_room].name);

    // Print the objects in the current room
    for (int i = 0; i < house[current_room].num_objects; i++) {
        printf("There is a %s here.\n", house[current_room].objects[i].name);
    }

    // Print the exits from the current room
    printf("Exits: ");
    if (current_room > 0) {
        printf("n");
    }
    if (current_room < ROOMS - 1) {
        printf("s");
    }
    if (current_room % 2 == 0) {
        printf("e");
    }
    if (current_room % 2 == 1) {
        printf("w");
    }
    printf("\n");
}

// Move the player
void move_player(int direction) {
    switch (direction) {
        case 0:
            if (current_room > 0) {
                current_room--;
            }
            break;
        case 1:
            if (current_room < ROOMS - 1) {
                current_room++;
            }
            break;
        case 2:
            if (current_room % 2 == 0) {
                current_room++;
            }
            break;
        case 3:
            if (current_room % 2 == 1) {
                current_room--;
            }
            break;
    }
}

// Interact with an object
void interact_with_object(Object *object) {
    switch (object->type) {
        case OBJECT_DOOR:
            printf("You open the door.\n");
            break;
        case OBJECT_WINDOW:
            printf("You look out the window.\n");
            break;
        case OBJECT_CHAIR:
            printf("You sit down in the chair.\n");
            break;
        case OBJECT_TABLE:
            printf("You put your hand on the table.\n");
            break;
        case OBJECT_BED:
            printf("You lie down on the bed.\n");
            break;
        case OBJECT_LAMP:
            printf("You turn on the lamp.\n");
            break;
        case OBJECT_BOOKCASE:
            printf("You open the bookcase.\n");
            break;
        case OBJECT_PAINTING:
            printf("You look at the painting.\n");
            break;
        case OBJECT_RUG:
            printf("You step on the rug.\n");
            break;
        case OBJECT_STATUE:
            printf("You touch the statue.\n");
            break;
    }
}